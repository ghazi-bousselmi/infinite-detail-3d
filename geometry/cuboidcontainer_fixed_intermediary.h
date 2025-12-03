// Copyright(C) 2016  Ghazi Bousselmi <https://sites.google.com/site/ghazibousselmi>
//
// This program is free software : you can redistribute it and / or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.If not, see <http://www.gnu.org/licenses/>.

#pragma once

#include "rendering.h"
#include "cuboidcontainer_fixed.h"

template<
    typename TSize, 			
    typename TFloat,
    int N, 					// space dimension, MUST BE 3 for now
    int FirstSubLevel_Log2Subdiv,		// the fixed size of the edge subdivision
    typename CTypeHolder,			// base type of the contained element, must be encapsulated into either CPtrTypeHolder or CPlainTypeHolder, see [#include "base.h"]
    typename TColor, typename TDensity		// the color
    >
class CCuboidVolumeContainer_Fixed_Intermediary_Ptr:
  public CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolder, false, TColor, TDensity>
{
public:
  CCuboidVolumeContainer_Fixed_Intermediary_Ptr(TSize nContainingBoxEdgeSize, TSize FirstSubLevel_EdgeSize, const cml::vector<int, cml::fixed<N> >& myCoordinates)
  : CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolder, false, TColor, TDensity>
  (nContainingBoxEdgeSize, FirstSubLevel_EdgeSize, myCoordinates)
  {
    memset(&this->m_elements[0], 0, sizeof(typename CTypeHolder::TBaseType) * this->m_FirstSubLevel_ElementCount_Overall );
    for (int i = 1; i < FirstSubLevel_Log2Subdiv; i++)
    {
      m_mipmapPresence[i].resize( (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) );
      memset( &(m_mipmapPresence[i][0]), 0, sizeof(m_mipmapPresence[i][0]) * m_mipmapPresence[i].size() );

      m_mipmapColor[i].resize( (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) );
      memset( &(m_mipmapColor[i][0]), 0, sizeof(m_mipmapColor[i][0]) * m_mipmapColor[i].size() );
    }
  }
  
  typedef CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolder, false, TColor, TDensity> TParent;
  
  // [0]=2^L*2^L*2^L (but [0] is actually not used), [1]=2^(L-1)x2^(L-1)x2^(L-1) ... [N-1]=2^1x2^1x2^1
  std::vector<unsigned char >			m_mipmapPresence[ FirstSubLevel_Log2Subdiv ]; 
  std::vector<CColored<TColor, TDensity> >	m_mipmapColor[ FirstSubLevel_Log2Subdiv ]; 

public:

  template<typename FinalElementType>
  inline void AddVolumeFinalItem(const FinalElementType& element, 
			   const typename TParent::TIntCoordinates& elementCoordinates, // coordinates in world units, in the frame of the outermost container
			   TSize ElementContainingBoxEdgeSize,
			   TSize ____FirstSubLevel_EdgeSize
			  )
  {
    
    typename TParent::TIntCoordinates min_;
    typename TParent::TIntCoordinates max_;
    for (int i = 0; i < N; i++)
    {
      min_[i] = (elementCoordinates[i]						) / ____FirstSubLevel_EdgeSize - this->m_myCoordinates[i] * this->m_FirstSubLevel_ElementCount;
      if (min_[i] < 0) 
	min_[i] = 0;
      max_[i] = (elementCoordinates[i] + ElementContainingBoxEdgeSize - 1	) / ____FirstSubLevel_EdgeSize - this->m_myCoordinates[i] * this->m_FirstSubLevel_ElementCount;
      if (max_[i] > this->m_FirstSubLevel_ElementCount - 1) 
	  max_[i] = this->m_FirstSubLevel_ElementCount - 1;
      if (min_[i] > max_[i])
	return;
    }
   
    // adjust the min max filled stuff
    for (int i = 0; i < 3; i++)
    {
      if (this->m_minimumFilledCoordinates[i] > min_[i] * 1)
	  this->m_minimumFilledCoordinates[i] = min_[i] * 1;
      if (this->m_maximumFilledCoordinates[i] < max_[i] * 1 + 1)
	  this->m_maximumFilledCoordinates[i] = max_[i] * 1 + 1;
    }
    
    const TColor& c = element->GetColor();
    register TSize Sub_FirstSubLevel_EdgeSize = ____FirstSubLevel_EdgeSize / CTypeHolder::TNonPtrType::m_FirstSubLevel_ElementCount;

    int KK = 1;
    for (typename TParent::TIntCoordinates coordinatesInMyframe = min_ ; ; KK++)
    {
      /*
      printf("S:%6i | %6i : Inter -AddVolumeFinalItem[ to %i ] this=(%8i %8i %8i) (%8i %8i %8i) into (%8i %8i %8i)=(%8i %8i %8i) min(%2i %2i %2i) max(%2i %2i %2i)\n", 
	    (int)____FirstSubLevel_EdgeSize, (int)ElementContainingBoxEdgeSize, KK, 
	    this->m_myCoordinates[0], this->m_myCoordinates[1], this->m_myCoordinates[2],
	    elementCoordinates[0], elementCoordinates[1], elementCoordinates[2], 
	    coordinatesInMyframe[0], coordinatesInMyframe[1], coordinatesInMyframe[2],
	    element->m_myWorldCoordinates[0], element->m_myWorldCoordinates[1], element->m_myWorldCoordinates[2],
	    min_[0], min_[1], min_[2], max_[0], max_[1], max_[2]
	    );
      */
      
      // ACTION
      register typename CTypeHolder::TBaseType& e = this->m_elements[coordinatesInMyframe[0] | (coordinatesInMyframe[1] << this->m_FirstSubLevel_Log2Subdiv) | (coordinatesInMyframe[2] << this->m_FirstSubLevel_Log2Subdiv_2)];
      if (!e)
	e = new typename CTypeHolder::TNonPtrType(____FirstSubLevel_EdgeSize, Sub_FirstSubLevel_EdgeSize, (((int)this->m_FirstSubLevel_ElementCount) * this->m_myCoordinates) + coordinatesInMyframe);
      
      e->AddVolumeFinalItem<FinalElementType>(element, elementCoordinates, ElementContainingBoxEdgeSize, Sub_FirstSubLevel_EdgeSize);

      for (int mipmapShift = 1; mipmapShift < FirstSubLevel_Log2Subdiv; mipmapShift++)
      {
	int n = MIPMAP_SHIFT(mipmapShift, coordinatesInMyframe[0], coordinatesInMyframe[1], coordinatesInMyframe[2]);
	m_mipmapPresence[mipmapShift][ n ] = 1;
	m_mipmapColor   [mipmapShift][ n ].AddColorDensity(c);
      }
      this->m_color.AddColorDensity(c);
      
      // NEXT index
      for (int i = 0 ; i < N ; i++)
      {
	coordinatesInMyframe[i]++;
	if (i < N-1 && coordinatesInMyframe[i] > max_[i])
	  coordinatesInMyframe[i] = min_[i];
	else
	  break;
      }
      
      // EXIT condition
      if (coordinatesInMyframe[N-1] > max_[N-1])
	break;
    }
  }
  
  
  template<typename FinalElementType>
  inline void AddFinalItem(const FinalElementType& element, const typename TParent::TIntCoordinates& elementCoordinates, TSize ____FirstSubLevel_EdgeSize /* my subitems edge size*/)
  {    
    register TSize Sub_FirstSubLevel_EdgeSize = ____FirstSubLevel_EdgeSize / CTypeHolder::TNonPtrType::m_FirstSubLevel_ElementCount;

    const typename TParent::TIntCoordinates coordinatesInMyframe = elementCoordinates / ____FirstSubLevel_EdgeSize - this->m_myCoordinates * ((int)this->m_FirstSubLevel_ElementCount);
    register typename CTypeHolder::TBaseType  &  e = this->m_elements[coordinatesInMyframe[0] | (coordinatesInMyframe[1] << this->m_FirstSubLevel_Log2Subdiv) | (coordinatesInMyframe[2] << this->m_FirstSubLevel_Log2Subdiv_2) /*cml::dot(this->m_coordinatesToIndex, coordinatesInMyframe)*/];
    if (!e)
      e = new typename CTypeHolder::TNonPtrType(____FirstSubLevel_EdgeSize, Sub_FirstSubLevel_EdgeSize, (((int)this->m_FirstSubLevel_ElementCount) * this->m_myCoordinates) + coordinatesInMyframe);
    e->AddFinalItem<FinalElementType>(element, elementCoordinates, Sub_FirstSubLevel_EdgeSize);

    const TColor& c = element.GetColor();
    for (int mipmapShift = 1; mipmapShift < FirstSubLevel_Log2Subdiv; mipmapShift++)
    {
	int n = MIPMAP_SHIFT(mipmapShift, coordinatesInMyframe[0], coordinatesInMyframe[1], coordinatesInMyframe[2]);
	m_mipmapPresence[mipmapShift][ n ] = 1;
	m_mipmapColor   [mipmapShift][ n ].AddColorDensity(c);
    }
    this->m_color.AddColorDensity(c);    
    
    // adjust the min max filled stuff
    for (int i = 0; i < 3; i++)
    {
      if (this->m_minimumFilledCoordinates[i] > coordinatesInMyframe[i] * 1)
	  this->m_minimumFilledCoordinates[i] = coordinatesInMyframe[i] * 1;
      if (this->m_maximumFilledCoordinates[i] < coordinatesInMyframe[i] * 1 + 1)
	  this->m_maximumFilledCoordinates[i] = coordinatesInMyframe[i] * 1 + 1;
    }
  }
  
#ifdef CHECK_CONTAINED_CHILD
#	undef CHECK_CONTAINED_CHILD
#endif
  
#define CHECK_CONTAINED_CHILD(x, y, z, Function_) 												\
    if (	(_pE = this->m_elements[ (x) | (y) | (z) ]) && _pE->m_color.m_density != 0							\
      && 	_pE->Function_<TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>(renderingData, alternateSpacePoint, Sub____EdgeSize, (UID << this->m_FirstSubLevel_Log2Subdiv_3) | (x) | (y) | (z), level+1 ) 	)		\
    {																		\
      /*if (renderingData.color.u32 == 0)													\
	printf("5. Bridge return true, color=0\n");*/												\
      /* if ( false	&&	renderingData.cameraRay->spacePoint[1] == nY_Echo) 								\
	printf("%6.2f\n", (float)renderingData.currentFoundZ);	*/										\
      return true;																\
    }

#define	MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR()													\
	0 == (_pE = this->m_elements[ MIPMAP_SHIFT(0, pos[0], pos[1], pos[2]) ]) || 0 == _pE->m_color.m_density


  template<typename TCameraElement, typename TCameraLOSElement, bool bCamerabNormalizeLOS>
  inline bool RayTrace(STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData,
		       const cml::vector<TFloat, cml::fixed<N> >& alternateSpacePoint,
		       TSize ____EdgeSize,
		       register ULLI UID,
		       register unsigned int level
		      )
  {
    /*
    typename STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>::STRenderingData_ZOptimization
      ZOptimization = { 0.0f, 1e+20f };
    
    if (renderingData.prevZOptimization)
    {
      typename STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>::TZOptimization_map& m = renderingData.prevZOptimization->operator[](level);
      typename STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>::TZOptimization_map::iterator it;
      if ( (it = m.find(UID)) != m.end() )
      {
	ZOptimization = it->second;
	m.erase(it);
	if (minZ < ZOptimization.fZ - 10.0f)
	    minZ = ZOptimization.fZ - 10.0f;
      }
    }*/
    

    RAYTRACE_DECLARE_VARIABLES____1();
    
    COMPUTE_P0_n_deltaP();

    COMPUTE_FULL_MINZ_MAXZ____XXX();
    VALIDAT_FULL_MINZ_MAXZ();

    register typename CTypeHolder::TBaseType  _pE;
    
    RAYTRACE_DECLARE_VARIABLES____2();


    if ( ((unsigned int*)deltaP)[0] != 0 && ((unsigned int*)deltaP)[1] != 0 && ((unsigned int*)deltaP)[2] != 0)
    {
	for ( ; currentSearchZ <= maxZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP( ; );
	    
	test_these_coords__111: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____111();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__111, RayTrace____111);      
	} // for ( ; currentSearchZ <= maxZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] != 0 && ((unsigned int*)deltaP)[1] != 0 && ((unsigned int*)deltaP)[2] == 0)
    {
	for ( ; currentSearchZ <= maxZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP( ; );
	    
	test_these_coords__110: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____110();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__110, RayTrace____110);      
	} // for ( ; currentSearchZ <= maxZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] != 0 && ((unsigned int*)deltaP)[1] == 0 && ((unsigned int*)deltaP)[2] != 0)
    {
	for ( ; currentSearchZ <= maxZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP( ; );
	    
	test_these_coords__101: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____101();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__101, RayTrace____101);
	} // for ( ; currentSearchZ <= maxZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] != 0 && ((unsigned int*)deltaP)[1] == 0 && ((unsigned int*)deltaP)[2] == 0)
    {
	for ( ; currentSearchZ <= maxZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP( ; );
	    
	test_these_coords__100: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____100();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__100, RayTrace____100);
	} // for ( ; currentSearchZ <= maxZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] == 0 && ((unsigned int*)deltaP)[1] != 0 && ((unsigned int*)deltaP)[2] != 0)
    {
	for ( ; currentSearchZ <= maxZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP( ; );
	    
	test_these_coords__011: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____011();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__011, RayTrace____011);
	} // for ( ; currentSearchZ <= maxZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] == 0 && ((unsigned int*)deltaP)[1] != 0 && ((unsigned int*)deltaP)[2] == 0)
    {
	for ( ; currentSearchZ <= maxZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP( ; );
	    
	test_these_coords__010: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____010();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__010, RayTrace____010);
	} // for ( ; currentSearchZ <= maxZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] == 0 && ((unsigned int*)deltaP)[1] == 0 && ((unsigned int*)deltaP)[2] != 0)
    {
	for ( ; currentSearchZ <= maxZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP( ; );
	    
	test_these_coords__001: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____001();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__001, RayTrace____001);
	} // for ( ; currentSearchZ <= maxZ ; )
    }

    end__: 
    return false;
  }


  template<typename TCameraElement, typename TCameraLOSElement, bool bCamerabNormalizeLOS>
  inline bool RayTrace____111(STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData,
		       const cml::vector<TFloat, cml::fixed<N> >& alternateSpacePoint,
		       TSize ____EdgeSize,
		       register ULLI UID,
		       register unsigned int level
		      )
  {
    RAYTRACE_DECLARE_VARIABLES____1();
    
    COMPUTE_P0_n_deltaP();				// 0
    
    COMPUTE_FULL_MINZ_MAXZ____111();			// 1
    VALIDAT_FULL_MINZ_MAXZ();

    register typename CTypeHolder::TBaseType  _pE;
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      			// 2
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( ; );				// 3
	
    test_these_coords__111: 	
      COMPUTE_CURBOX_MINZ_MAXZ____111();		// 4
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__111, RayTrace____111);      
    } 
    end__: 
    return false;
  }

  
  template<typename TCameraElement, typename TCameraLOSElement, bool bCamerabNormalizeLOS>
  inline bool RayTrace____110(STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData,
		       const cml::vector<TFloat, cml::fixed<N> >& alternateSpacePoint,
		       TSize ____EdgeSize,
		       register ULLI UID,
		       register unsigned int level
		      )
  {
    RAYTRACE_DECLARE_VARIABLES____1();
    
    COMPUTE_P0_n_deltaP();
    
    COMPUTE_FULL_MINZ_MAXZ____110();
    VALIDAT_FULL_MINZ_MAXZ();

    register typename CTypeHolder::TBaseType  _pE;
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( ; );
	
    test_these_coords__110: 	
      COMPUTE_CURBOX_MINZ_MAXZ____110();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__110, RayTrace____110);      
    } 
    end__: 
    return false;
  }

  
  template<typename TCameraElement, typename TCameraLOSElement, bool bCamerabNormalizeLOS>
  inline bool RayTrace____101(STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData,
		       const cml::vector<TFloat, cml::fixed<N> >& alternateSpacePoint,
		       TSize ____EdgeSize,
		       register ULLI UID,
		       register unsigned int level
		      )
  {
    RAYTRACE_DECLARE_VARIABLES____1();
    
    COMPUTE_P0_n_deltaP();
    
    COMPUTE_FULL_MINZ_MAXZ____101();
    VALIDAT_FULL_MINZ_MAXZ();

    register typename CTypeHolder::TBaseType  _pE;
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( ; );
	
    test_these_coords__101: 	
      COMPUTE_CURBOX_MINZ_MAXZ____101();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__101, RayTrace____101);      
    } 
    end__: 
    return false;
  }

  
  template<typename TCameraElement, typename TCameraLOSElement, bool bCamerabNormalizeLOS>
  inline bool RayTrace____100(STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData,
		       const cml::vector<TFloat, cml::fixed<N> >& alternateSpacePoint,
		       TSize ____EdgeSize,
		       register ULLI UID,
		       register unsigned int level
		      )
  {
    RAYTRACE_DECLARE_VARIABLES____1();
    
    COMPUTE_P0_n_deltaP();
    
    COMPUTE_FULL_MINZ_MAXZ____100();
    VALIDAT_FULL_MINZ_MAXZ();

    register typename CTypeHolder::TBaseType  _pE;
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( ; );
	
    test_these_coords__100: 	
      COMPUTE_CURBOX_MINZ_MAXZ____100();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__100, RayTrace____100);      
    } 
    end__: 
    return false;
  }

  
  template<typename TCameraElement, typename TCameraLOSElement, bool bCamerabNormalizeLOS>
  inline bool RayTrace____011(STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData,
		       const cml::vector<TFloat, cml::fixed<N> >& alternateSpacePoint,
		       TSize ____EdgeSize,
		       register ULLI UID,
		       register unsigned int level
		      )
  {
    RAYTRACE_DECLARE_VARIABLES____1();
    
    COMPUTE_P0_n_deltaP();
    
    COMPUTE_FULL_MINZ_MAXZ____011();
    VALIDAT_FULL_MINZ_MAXZ();

    register typename CTypeHolder::TBaseType  _pE;
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( ; );
	
    test_these_coords__011: 	
      COMPUTE_CURBOX_MINZ_MAXZ____011();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__011, RayTrace____011);      
    } 
    end__: 
    return false;
  }

  
  template<typename TCameraElement, typename TCameraLOSElement, bool bCamerabNormalizeLOS>
  inline bool RayTrace____010(STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData,
		       const cml::vector<TFloat, cml::fixed<N> >& alternateSpacePoint,
		       TSize ____EdgeSize,
		       register ULLI UID,
		       register unsigned int level
		      )
  {
    RAYTRACE_DECLARE_VARIABLES____1();
    
    COMPUTE_P0_n_deltaP();
    
    COMPUTE_FULL_MINZ_MAXZ____010();
    VALIDAT_FULL_MINZ_MAXZ();

    register typename CTypeHolder::TBaseType  _pE;
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( ; );
	
    test_these_coords__010: 	
      COMPUTE_CURBOX_MINZ_MAXZ____010();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__010, RayTrace____010);      
    } 
    end__: 
    return false;
  }

  
  template<typename TCameraElement, typename TCameraLOSElement, bool bCamerabNormalizeLOS>
  inline bool RayTrace____001(STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData,
		       const cml::vector<TFloat, cml::fixed<N> >& alternateSpacePoint,
		       TSize ____EdgeSize,
		       register ULLI UID,
		       register unsigned int level
		      )
  {
    RAYTRACE_DECLARE_VARIABLES____1();
    
    COMPUTE_P0_n_deltaP();
    
    COMPUTE_FULL_MINZ_MAXZ____001();
    VALIDAT_FULL_MINZ_MAXZ();

    register typename CTypeHolder::TBaseType  _pE;
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( ; );
	
    test_these_coords__001: 	
      COMPUTE_CURBOX_MINZ_MAXZ____001();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____INT_PTR() , test_these_coords__001, RayTrace____001);      
    } 
    end__: 
    return false;
  }

  
};







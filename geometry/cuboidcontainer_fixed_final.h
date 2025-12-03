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


////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Final containers are meant to hold either:
// - a single object 
// - collections of objects
//
// The collection must offer a method "void push_back(const FINALTYPE& element);"
// In case of single object and not a collection, the object must offer a method "void push_back(const FINALTYPE& element);" which should be equivalent to the assignment operator
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

template<
    typename TSize, 		
    typename TFloat,
    int N, 					// space dimension, MUST BE 3 for now
    int FirstSubLevel_Log2Subdiv,		// the fixed size of the edge subdivision
    typename CTypeHolder,			// base type of the contained element, must be encapsulated into either CPtrTypeHolder or CPlainTypeHolder, see [#include "base.h"]
    typename CTypeHolderCollection,		// base type of the collection container for THE VERY FINAL contained elements, must be encapsulated into either CPtrTypeHolder or CPlainTypeHolder, see [#include "base.h"]
						// if no collection is needed but rather the final item itself, then CTypeHolder and CTypeHolderCollection should be the same
    typename TColor, typename TDensity		// the color
    >
class CCuboidVolumeContainer_Fixed_Final_Ptr:
  public CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolderCollection, true, TColor, TDensity>
{
public:
  CCuboidVolumeContainer_Fixed_Final_Ptr(TSize nContainingBoxEdgeSize, TSize FirstSubLevel_EdgeSize, const cml::vector<int, cml::fixed<N> >& myCoordinates)
  : CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolderCollection, true, TColor, TDensity>
  (nContainingBoxEdgeSize, FirstSubLevel_EdgeSize, myCoordinates)
  {
    memset(&this->m_elements[0], 0, sizeof(typename CTypeHolderCollection::TBaseType) * this->m_FirstSubLevel_ElementCount_Overall);
  }
  
  typedef CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolderCollection, true, TColor, TDensity> TParent;
  
public:
  template<typename FinalElementType, bool bCoordinatesAreInWorldCoordinates>
  inline void AddFinalItem(const FinalElementType& element, const typename TParent::TIntCoordinates& myCoordinates, const typename TParent::TIntCoordinates& elementCoordinates, TSize FirstSubLevel_EdgeSize /* my subitems edge size*/)
  {
    // the two coordinates MUST be of the same nature
    // - either world coordinates   : [X, Y, Z ...] must be in [0 .. 2^Log2Subdiv * EdgeSize -1 ]
    // - or coordinates in my frame : [X, Y, Z ...] must be in [0 .. 2^Log2Subdiv -1 ]
    
    AddFinalItem<FinalElementType, bCoordinatesAreInWorldCoordinates>(element, elementCoordinates - myCoordinates, FirstSubLevel_EdgeSize);
  }
  
  template<typename FinalElementType, bool bCoordinatesAreInWorldCoordinates>
  inline void AddFinalItem(const FinalElementType& element, const typename TParent::TIntCoordinates& elementCoordinates, TSize ____FirstSubLevel_EdgeSize /* my subitems edge size*/)
  {    
    typename TParent::TIntCoordinates coordinatesInMyframe = elementCoordinates / ____FirstSubLevel_EdgeSize;
    register typename CTypeHolderCollection::TBaseType  &   e = this->m_elements[coordinatesInMyframe[0] | (coordinatesInMyframe[1] << this->m_FirstSubLevel_Log2Subdiv) | (coordinatesInMyframe[2] << this->m_FirstSubLevel_Log2Subdiv_2) /*cml::dot(this->m_coordinatesToIndex, coordinatesInMyframe)*/];
    if (!e) 
      e = new typename CTypeHolderCollection::TNonPtrType();
    e->push_back(element);
    this->m_color.m_density ++;
  }  
};


template<
    typename TSize, 			
    typename TFloat,
    int N, 					// space dimension, MUST BE 3 for now
    int FirstSubLevel_Log2Subdiv,		// the fixed size of the edge subdivision
    typename CTypeHolder,			// base type of the contained element, must be encapsulated into either CPtrTypeHolder or CPlainTypeHolder, see [#include "base.h"]
    typename CTypeHolderCollection,		// base type of the collection container for THE VERY FINAL contained elements, must be encapsulated into either CPtrTypeHolder or CPlainTypeHolder, see [#include "base.h"]
						// if no collection is needed but rather the final item itself, then CTypeHolder and CTypeHolderCollection should be the same
    typename TColor, typename TDensity		// the color
    >
class CCuboidVolumeContainer_Fixed_Final_Plain:
  public CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolderCollection, true, TColor, TDensity>
{
public:
  CCuboidVolumeContainer_Fixed_Final_Plain(TSize nContainingBoxEdgeSize, TSize FirstSubLevel_EdgeSize, const cml::vector<int, cml::fixed<N> >& myCoordinates)
  : CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolderCollection, true, TColor, TDensity>
  (nContainingBoxEdgeSize, FirstSubLevel_EdgeSize, myCoordinates)
  {
    memset(&this->m_elements[0], 0, sizeof(typename CTypeHolderCollection::TBaseType) * this->m_FirstSubLevel_ElementCount_Overall);
    for (int i = 1; i < FirstSubLevel_Log2Subdiv; i++)
    {
      m_mipmapPresence[i].resize( (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) );
      memset( &(m_mipmapPresence[i][0]), 0, sizeof(m_mipmapPresence[i][0]) * m_mipmapPresence[i].size() );

      m_mipmapColor[i].resize( (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) );
      memset( &(m_mipmapColor[i][0]), 0, sizeof(m_mipmapColor[i][0]) * m_mipmapColor[i].size() );
    }
  }
  
  typedef CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolderCollection, true, TColor, TDensity> TParent;

  // [0]=2^L*2^L*2^L (but [0] is actually not used), [1]=2^(L-1)x2^(L-1)x2^(L-1) ... [N-1]=2^1x2^1x2^1
  std::vector<unsigned char >			m_mipmapPresence[ FirstSubLevel_Log2Subdiv ]; 
  std::vector<CColored<TColor, TDensity> >	m_mipmapColor[ FirstSubLevel_Log2Subdiv ]; 
  
public:
  
  
  template<typename FinalElementType>
  inline void AddFinalItem(const FinalElementType& element, const typename TParent::TIntCoordinates& elementCoordinates, 
			   TSize ____FirstSubLevel_EdgeSize /* my subitems edge size*/)
  {    
    typename TParent::TIntCoordinates coordinatesInMyframe = elementCoordinates / ____FirstSubLevel_EdgeSize - this->m_myCoordinates * ((int)this->m_FirstSubLevel_ElementCount);
    for (int i = 0; i < N; i++)
    {
      if (coordinatesInMyframe[i] < 0)
	coordinatesInMyframe[i] = 0;
      if (coordinatesInMyframe[i] > this->m_FirstSubLevel_ElementCount - 1)
	coordinatesInMyframe[i] = this->m_FirstSubLevel_ElementCount - 1;
    }
    register unsigned int nImmediateSubItemIndex = coordinatesInMyframe[0] | (coordinatesInMyframe[1] << this->m_FirstSubLevel_Log2Subdiv) | (coordinatesInMyframe[2] << this->m_FirstSubLevel_Log2Subdiv_2);
    this->m_elements[nImmediateSubItemIndex] = element;
    
    const TColor& c = element.GetColor();
    for (int mipmapShift = 1; mipmapShift < FirstSubLevel_Log2Subdiv; mipmapShift++)
    {
      int n = MIPMAP_SHIFT(mipmapShift, coordinatesInMyframe[0], coordinatesInMyframe[1], coordinatesInMyframe[2]);
      m_mipmapPresence[mipmapShift][ n ] = 1;
      m_mipmapColor   [mipmapShift][ n ].AddColorDensity(c);
    }
      
    this->m_color.AddColorDensity(c);
    
    // adjust the min max filled stuff
    int nHallowness = 0;
    for (int i = 0; i < N; i++)
    {
      if (this->m_minimumFilledCoordinates[i] > coordinatesInMyframe[i] - nHallowness)		// this 1 is the measure of hallowness of the object, the maximim empty space length between matter particles, 
	  this->m_minimumFilledCoordinates[i] = max(0, coordinatesInMyframe[i] - nHallowness);	// should be configurable, selectable
      if (this->m_maximumFilledCoordinates[i] < coordinatesInMyframe[i] + 1 + nHallowness)
	  this->m_maximumFilledCoordinates[i] = min(this->m_FirstSubLevel_ElementCount, coordinatesInMyframe[i] + 1 + nHallowness);
    }
  }
 
#ifdef CHECK_CONTAINED_CHILD
#	undef CHECK_CONTAINED_CHILD
#endif
 
 
#define CHECK_CONTAINED_CHILD(x, y, z, Function_) 												\
  {																		\
      if ( 0 != this->m_elements[ (x) | (y) | (z) ].u32 )											\
      { 																	\
	renderingData.color.u32 = this->m_elements[ (x) | (y) | (z) ].u32; 									\
	renderingData.currentFoundZ = currentSearchZ; 												\
	return true; 																\
      }																		\
  }  

#define MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN()													\
	renderingData.color.u32 = mipmapShift_PreviousColor; 													\
	renderingData.currentFoundZ = mipmapShift_fPreviousMinZ; 												\
	return true;																		\

#define	MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN()															\
	0 == this->m_elements[ MIPMAP_SHIFT(0, pos[0], pos[1], pos[2]) ].u32
	

  template<typename TCameraElement, typename TCameraLOSElement, bool bCamerabNormalizeLOS>
  inline /*__attribute__((__always_inline__))*/ bool RayTrace (
		      STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>	& renderingData,
		      const cml::vector<TFloat, cml::fixed<N> >& alternateSpacePoint,
		      TSize ____EdgeSize,
		       register ULLI UID,
		       register unsigned int level
		      )
  {
    RAYTRACE_DECLARE_VARIABLES____1();

    COMPUTE_P0_n_deltaP();
    
    COMPUTE_FULL_MINZ_MAXZ____XXX();
    VALIDAT_FULL_MINZ_MAXZ();    
    
    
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
	  ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	    
	test_these_coords__111: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____111();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__111, RayTrace____111);      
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
	  ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	    
	test_these_coords__110: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____110();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__110, RayTrace____110);      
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
	  ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	    
	test_these_coords__101: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____101();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__101, RayTrace____101);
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
	  ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	    
	test_these_coords__100: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____100();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__100, RayTrace____100);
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
	  ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	    
	test_these_coords__011: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____011();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__011, RayTrace____011);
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
	  ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	    
	test_these_coords__010: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____010();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__010, RayTrace____010);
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
	  ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	    
	test_these_coords__001: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____001();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__001, RayTrace____001);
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
    
    COMPUTE_P0_n_deltaP();
    
    COMPUTE_FULL_MINZ_MAXZ____111();
    VALIDAT_FULL_MINZ_MAXZ();
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	
    test_these_coords__111: 	
      COMPUTE_CURBOX_MINZ_MAXZ____111();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__111, RayTrace____111);      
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
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	
    test_these_coords__110: 	
      COMPUTE_CURBOX_MINZ_MAXZ____110();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__110, RayTrace____110);      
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
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	
    test_these_coords__101: 	
      COMPUTE_CURBOX_MINZ_MAXZ____101();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__101, RayTrace____101);      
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
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	
    test_these_coords__100: 	
      COMPUTE_CURBOX_MINZ_MAXZ____100();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__100, RayTrace____100);      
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
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	
    test_these_coords__011: 	
      COMPUTE_CURBOX_MINZ_MAXZ____011();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__011, RayTrace____011);      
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
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	
    test_these_coords__010: 	
      COMPUTE_CURBOX_MINZ_MAXZ____010();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__010, RayTrace____010);      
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
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP( MIPMAP_ZOOM_OUT_of_0_POST_PROCESS____FINAL_PLAIN() );
	
    test_these_coords__001: 	
      COMPUTE_CURBOX_MINZ_MAXZ____001();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____FINAL_PLAIN() , test_these_coords__001, RayTrace____001);      
    } 
    end__: 
    return false;
  }


};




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

#include <map>

#include "rendering.h"
#include "cuboidcontainer_fixed.h"


#define __bVerbose__ false

template<
    typename TSize, 		
    typename TFloat,
    int N, 					// space dimension, MUST BE 3 for now
    typename TColor,
    typename TCameraElement, 
    typename TCameraLOSElement, 
    bool bCamerabNormalizeLOS
    >
class CCuboidVolumeContainer_Fixed_Bridge_Wrapper
{
public:  
  virtual bool RayTrace   	 (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level) = 0;
  virtual bool RayTrace____111   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level) = 0;
  virtual bool RayTrace____110   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level) = 0;
  virtual bool RayTrace____101   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level) = 0;
  virtual bool RayTrace____100   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level) = 0;
  virtual bool RayTrace____011   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level) = 0;
  virtual bool RayTrace____010   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level) = 0;
  virtual bool RayTrace____001   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level) = 0;

  virtual TColor GetColor() = 0;
  
  
  cml::vector<int, cml::fixed<N> >	m_myWorldCoordinates;
  TSize 				m_EdgeSize;
};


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
						// must inherit from "CCuboidVolumeContainer_Fixed_Bridge_Wrapper"
    typename CTypeHolderCollection,		// base type of the collection container for THE VERY FINAL contained elements, must be encapsulated into either CPtrTypeHolder or CPlainTypeHolder, see [#include "base.h"]
						// if no collection is needed but rather the final item itself, then CTypeHolder and CTypeHolderCollection should be the same
    typename TColor, typename TDensity		// the color
    >
class CCuboidVolumeContainer_Fixed_Bridge_Ptr_Ptr:
 public CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolderCollection, false, TColor, TDensity>
{
public:
  CCuboidVolumeContainer_Fixed_Bridge_Ptr_Ptr(TSize nContainingBoxEdgeSize, TSize FirstSubLevel_EdgeSize, const cml::vector<int, cml::fixed<N> >& myCoordinates)
  : CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolderCollection, false, TColor, TDensity>
  (nContainingBoxEdgeSize, FirstSubLevel_EdgeSize, myCoordinates)
  {
    memset(&this->m_elements[0], 0, sizeof(typename CTypeHolderCollection::TBaseType) * this->m_FirstSubLevel_ElementCount_Overall );
    for (int i = 1; i < FirstSubLevel_Log2Subdiv; i++)
    {
      m_mipmapPresence[i].resize( (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) );
      memset( &(m_mipmapPresence[i][0]), 0, sizeof(m_mipmapPresence[i][0]) * m_mipmapPresence[i].size() );

      m_mipmapColor[i].resize( (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) );
      memset( &(m_mipmapColor[i][0]), 0, sizeof(m_mipmapColor[i][0]) * m_mipmapColor[i].size() );

      m_mipmapVolume[i].resize( (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) * (1 << (FirstSubLevel_Log2Subdiv - i)) );
      memset( &(m_mipmapVolume[i][0]), 0, sizeof(m_mipmapVolume[i][0]) * m_mipmapVolume[i].size() );
    }
  }
  
  typedef CCuboidVolumeContainer_Fixed<TSize, TFloat, N, FirstSubLevel_Log2Subdiv, CTypeHolderCollection, false, TColor, TDensity> TParent;
  
  // [0]=2^L*2^L*2^L (but [0] is actually not used), [1]=2^(L-1)x2^(L-1)x2^(L-1) ... [N-1]=2^1x2^1x2^1
  std::vector<unsigned char >					m_mipmapPresence[ FirstSubLevel_Log2Subdiv ]; 
  std::vector<CColored<TColor, TDensity> >			m_mipmapColor   [ FirstSubLevel_Log2Subdiv ]; 
  std::vector<typename CTypeHolderCollection::TBaseType>	m_mipmapVolume  [ FirstSubLevel_Log2Subdiv ]; 
    
  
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
      min_[i] = (elementCoordinates[i]	 					) / ____FirstSubLevel_EdgeSize - this->m_myCoordinates[i] * ((int)this->m_FirstSubLevel_ElementCount);
      if (min_[i] < 0) 
	min_[i] = 0;
      max_[i] = (elementCoordinates[i] + ElementContainingBoxEdgeSize - 1	) / ____FirstSubLevel_EdgeSize - this->m_myCoordinates[i] * ((int)this->m_FirstSubLevel_ElementCount);
      if (max_[i] > this->m_FirstSubLevel_ElementCount - 1) 
	  max_[i] = this->m_FirstSubLevel_ElementCount - 1;
      if (min_[i] > max_[i])
      {
	/*
	printf("S:%6i | %6i : RETURN Bridge-AddVolumeFinalItem[ %i ] this=(%8i %8i %8i) (%8i %8i %8i) min(%2i %2i %2i) max(%2i %2i %2i)\n", 
	      (int)____FirstSubLevel_EdgeSize, (int)ElementContainingBoxEdgeSize, i, 
	      this->m_myCoordinates[0], this->m_myCoordinates[1], this->m_myCoordinates[2],
	      elementCoordinates[0], elementCoordinates[1], elementCoordinates[2], 
	      min_[0], min_[1], min_[2], max_[0], max_[1], max_[2]
	      );
	*/
	
	return;
      }
    }

    // adjust the min max filled stuff
    for (int i = 0; i < 3; i++)
    {
      if (this->m_minimumFilledCoordinates[i] > min_[i])
	  this->m_minimumFilledCoordinates[i] = min_[i];
      if (this->m_maximumFilledCoordinates[i] < max_[i] + 1)
	  this->m_maximumFilledCoordinates[i] = max_[i] + 1;
    }
    
    int mipmapShift    = 0;
    int mipmapEdgeSize = ____FirstSubLevel_EdgeSize;
    int mipmapFirstSubLevel_ElementCount = this->m_FirstSubLevel_ElementCount;
    for ( ; ElementContainingBoxEdgeSize > mipmapEdgeSize && mipmapShift < FirstSubLevel_Log2Subdiv - 1 ; )
    {
      mipmapShift++;
      mipmapEdgeSize <<= 1;
      mipmapFirstSubLevel_ElementCount >>= 1;
    }

    const TColor& c = element->GetColor();
    int KK = 1;
    for (typename TParent::TIntCoordinates coordinatesInMyframe = min_ ; ; KK++)
    {
      // ACTION
      if (mipmapShift == 0)
      {
	/*
	printf("S:%6i | %6i : Bridge-AddVolumeFinalItem[ to %i ] this=(%8i %8i %8i) (%8i %8i %8i) into (%8i %8i %8i)=(%8i %8i %8i) min(%2i %2i %2i) max(%2i %2i %2i)\n", 
	      (int)____FirstSubLevel_EdgeSize, (int)ElementContainingBoxEdgeSize, KK, 
	      this->m_myCoordinates[0], this->m_myCoordinates[1], this->m_myCoordinates[2],
	      elementCoordinates[0], elementCoordinates[1], elementCoordinates[2], 
	      coordinatesInMyframe[0], coordinatesInMyframe[1], coordinatesInMyframe[2],
	      element->m_myWorldCoordinates[0], element->m_myWorldCoordinates[1], element->m_myWorldCoordinates[2],
	      min_[0], min_[1], min_[2], max_[0], max_[1], max_[2]
	      );
	*/
	unsigned int nIndex = MIPMAP_SHIFT(0, coordinatesInMyframe[0], coordinatesInMyframe[1], coordinatesInMyframe[2]);
	if (!this->m_elements[nIndex])
	  this->m_elements[nIndex] = new typename CTypeHolderCollection::TNonPtrType;      
	this->m_elements[nIndex]->push_back(element);
      }
      
#define COMBI_PRESENCE(x, y) (            ( max( ((unsigned char) x ) >> 4, y+1 )   << 4 )             |         (min(   (((unsigned char) x ) & 15) > 0 ? (((unsigned char) x ) & 15) : 15, y+1 ))      )
      
      for (int mipmapShift__ = 1; mipmapShift__ < FirstSubLevel_Log2Subdiv; mipmapShift__++)
      {
	int n = MIPMAP_SHIFT(mipmapShift__, coordinatesInMyframe[0], coordinatesInMyframe[1], coordinatesInMyframe[2]);
	m_mipmapPresence[mipmapShift__][ n ] = COMBI_PRESENCE( m_mipmapPresence[mipmapShift__][ n ], mipmapShift /*the one calculated above*/ );
	m_mipmapColor   [mipmapShift__][ n ].AddColorDensity(c);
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

    
    
    if (mipmapShift > 0)
    {
      for (int i = 0; i < N; i++)
      {
	min_[i] = (elementCoordinates[i] 					) / mipmapEdgeSize - this->m_myCoordinates[i] * mipmapFirstSubLevel_ElementCount;
	if (min_[i] < 0) 
	  min_[i] = 0;
	max_[i] = (elementCoordinates[i] + ElementContainingBoxEdgeSize - 1	) / mipmapEdgeSize - this->m_myCoordinates[i] * mipmapFirstSubLevel_ElementCount;
	if (max_[i] > mipmapFirstSubLevel_ElementCount - 1) 
	    max_[i] = mipmapFirstSubLevel_ElementCount - 1;
	if (min_[i] > max_[i])
	  return;
      }

      KK = 1;
      for (typename TParent::TIntCoordinates coordinatesInMyframe = min_ ; ; KK++)
      {
	/*
	printf("S:%6i -- %6i [%i] | %6i : Bridge-AddVolumeFinalItem[ to %i ] this=(%8i %8i %8i) (%8i %8i %8i) into (%8i %8i %8i)=(%8i %8i %8i) min(%2i %2i %2i) max(%2i %2i %2i)\n", 
	      (int)____FirstSubLevel_EdgeSize, mipmapEdgeSize, mipmapShift, (int)ElementContainingBoxEdgeSize, KK, 
	      this->m_myCoordinates[0], this->m_myCoordinates[1], this->m_myCoordinates[2],
	      elementCoordinates[0], elementCoordinates[1], elementCoordinates[2], 
	      coordinatesInMyframe[0], coordinatesInMyframe[1], coordinatesInMyframe[2],
	      element->m_myWorldCoordinates[0], element->m_myWorldCoordinates[1], element->m_myWorldCoordinates[2],
	      min_[0], min_[1], min_[2], max_[0], max_[1], max_[2]
	      );
	*/

	
	// ACTION
	unsigned int nIndex = MIPMAP_SHIFT(mipmapShift, coordinatesInMyframe[0] << mipmapShift, coordinatesInMyframe[1] << mipmapShift, coordinatesInMyframe[2] << mipmapShift);
	if (!this->m_mipmapVolume[mipmapShift][nIndex])
	  this->m_mipmapVolume[mipmapShift][nIndex] = new typename CTypeHolderCollection::TNonPtrType;      
	this->m_mipmapVolume[mipmapShift][nIndex]->push_back(element);
	      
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
    } // if (mipmapShift > 0)
    
    
  }


#ifdef CHECK_CONTAINED_CHILD
#	undef CHECK_CONTAINED_CHILD
#endif

#define CHECK_CONTAINED_CHILD(x, y, z, Function_) 												\
																		\
    if ( 0 != (_pE = this->m_elements[ (x) | (y) | (z) ]) && _pE->size()    ) 									\
    {																		\
      register bool bTestResult = false;													\
      register typename CTypeHolder::TBaseType* iterator__0 = &_pE->operator [](0);								\
      register int _pEN = _pE->size();														\
      register ULLI UID__ = (UID << this->m_FirstSubLevel_Log2Subdiv_3) | (x) | (y) | (z);							\
      while (_pEN) { _pEN >>= 1; UID__ <<= 1; }													\
      for ( _pEN = _pE->size()-1 ; _pEN >= 0 ; _pEN--, iterator__0++)										\
      {																		\
	renderingData.currentMaxZ    = min(maxZ, currentBox_maxZ);										\
	renderingData.currentSearchZ = max(minZ, currentSearchZ);										\
	bTestResult =  ( (*iterator__0)->Function_( renderingData, UID__ | _pEN, level+1 ) ) || bTestResult;					\
      }																		\
      if (bTestResult)																\
	return true;																\
    }																		

    
#define CHECK_CONTAINED_CHILD_VOLUME(nTmpMipMap, nTmpMipMap_nIndex, bTestResultGlobal, Function_) 						\
    if ( 0 != (_pE = m_mipmapVolume[ nTmpMipMap ][ nTmpMipMap_nIndex ] ) && _pE->size()    ) 							\
    {																		\
      register typename CTypeHolder::TBaseType* iterator__0 = &_pE->operator [](0);								\
      register ULLI UID__ = (UID << this->m_FirstSubLevel_Log2Subdiv_3) | nTmpMipMap_nIndex ;							\
      register int _pEN = _pE->size();														\
      while (_pEN) { _pEN >>= 1; UID__ <<= 1; }													\
      for ( _pEN = _pE->size()-1 ; _pEN >= 0 ; _pEN--, iterator__0++)										\
      {																		\
        renderingData.currentMaxZ    = maxZ;	/* for lack of better estimation of the MAXZ of this box */					\
	renderingData.currentSearchZ = max(minZ, currentSearchZ);										\
	bool bb = bTestResultGlobal;														\
	bTestResultGlobal =  ( (*iterator__0)->Function_( renderingData, UID__ | _pEN, level+1 ) ) || bTestResultGlobal;			\
	if (false) printf("%i: testing mipmap bridge %i @ %8i, E=%016llX, minZ=%f[%f] maxZ=%f found=%f, res=%i->%i, color=%08X\n", _pEN, nTmpMipMap, 			\
	nTmpMipMap_nIndex, (*iterator__0), renderingData.currentSearchZ, max(minZ, currentSearchZ), renderingData.currentMaxZ, 						\
	min(1e6f, renderingData.currentFoundZ), bb, bTestResultGlobal, renderingData.color.u32);								\
      }																		\
    }																		\
    
    
    
#define	MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR()											\
	0 == this->m_elements[ MIPMAP_SHIFT(0, pos[0], pos[1], pos[2]) ]
	

  template<typename TCameraElement, typename TCameraLOSElement, bool bCamerabNormalizeLOS>
  inline /*__attribute__((__always_inline__))*/  bool RayTrace
		      (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData,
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
    
    register typename CTypeHolderCollection::TBaseType  _pE;
    register bool bTestResultGlobal = false;
    int mipmapShift_nIndex_Volume[FirstSubLevel_Log2Subdiv];	memset(mipmapShift_nIndex_Volume, -1, sizeof(mipmapShift_nIndex_Volume));

    RAYTRACE_DECLARE_VARIABLES____2();
    
    if ( ((unsigned int*)deltaP)[0] != 0 && ((unsigned int*)deltaP)[1] != 0 && ((unsigned int*)deltaP)[2] != 0)
    {
	for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____111);
	    
	test_these_coords__111: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____111();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__111, RayTrace____111);
	} // for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] != 0 && ((unsigned int*)deltaP)[1] != 0 && ((unsigned int*)deltaP)[2] == 0)
    {
	for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____110);
	    
	test_these_coords__110: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____110();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__110, RayTrace____110);      
	} // for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] != 0 && ((unsigned int*)deltaP)[1] == 0 && ((unsigned int*)deltaP)[2] != 0)
    {
	for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____101);
	    
	test_these_coords__101: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____101();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__101, RayTrace____101);
	} // for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] != 0 && ((unsigned int*)deltaP)[1] == 0 && ((unsigned int*)deltaP)[2] == 0)
    {
	for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____100);
	    
	test_these_coords__100: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____100();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__100, RayTrace____100);
	} // for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] == 0 && ((unsigned int*)deltaP)[1] != 0 && ((unsigned int*)deltaP)[2] != 0)
    {
	for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____011);
	    
	test_these_coords__011: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____011();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__011, RayTrace____011);
	} // for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] == 0 && ((unsigned int*)deltaP)[1] != 0 && ((unsigned int*)deltaP)[2] == 0)
    {
	for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____010);
	    
	test_these_coords__010: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____010();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__010, RayTrace____010);
	} // for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; )
    }
    else if ( ((unsigned int*)deltaP)[0] == 0 && ((unsigned int*)deltaP)[1] == 0 && ((unsigned int*)deltaP)[2] != 0)
    {
	for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
	{
	  if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	    currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
	  
	  currentBox_maxZ = (currentSearchZ + 0.33);
	  CALCULATE_INT_POS();      
	  solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
	  ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____001);
	    
	test_these_coords__001: 	
	  COMPUTE_CURBOX_MINZ_MAXZ____001();
	  
	  if (currentBox_maxZ <= currentSearchZ) 
	    goto end__;

	  POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__001, RayTrace____001);
	} // for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; )
    }

    end__: 
    return bTestResultGlobal;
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

    register typename CTypeHolderCollection::TBaseType  _pE;
    register bool bTestResultGlobal = false;
    int mipmapShift_nIndex_Volume[FirstSubLevel_Log2Subdiv];	memset(mipmapShift_nIndex_Volume, -1, sizeof(mipmapShift_nIndex_Volume));
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____111);
	
    test_these_coords__111: 	
      COMPUTE_CURBOX_MINZ_MAXZ____111();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__111, RayTrace____111);      
    } 
    end__: 
    return bTestResultGlobal;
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
    
    register typename CTypeHolderCollection::TBaseType  _pE;
    register bool bTestResultGlobal = false;
    int mipmapShift_nIndex_Volume[FirstSubLevel_Log2Subdiv];	memset(mipmapShift_nIndex_Volume, -1, sizeof(mipmapShift_nIndex_Volume));
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____110);
	
    test_these_coords__110: 	
      COMPUTE_CURBOX_MINZ_MAXZ____110();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__110, RayTrace____110);      
    } 
    end__: 
    return bTestResultGlobal;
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
    
    register typename CTypeHolderCollection::TBaseType  _pE;
    register bool bTestResultGlobal = false;
    int mipmapShift_nIndex_Volume[FirstSubLevel_Log2Subdiv];	memset(mipmapShift_nIndex_Volume, -1, sizeof(mipmapShift_nIndex_Volume));
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____101);
	
    test_these_coords__101: 	
      COMPUTE_CURBOX_MINZ_MAXZ____101();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__101, RayTrace____101);      
    } 
    end__: 
    return bTestResultGlobal;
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
    
    register typename CTypeHolderCollection::TBaseType  _pE;
    register bool bTestResultGlobal = false;
    int mipmapShift_nIndex_Volume[FirstSubLevel_Log2Subdiv];	memset(mipmapShift_nIndex_Volume, -1, sizeof(mipmapShift_nIndex_Volume));
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____100);
	
    test_these_coords__100: 	
      COMPUTE_CURBOX_MINZ_MAXZ____100();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__100, RayTrace____100);      
    } 
    end__: 
    return bTestResultGlobal;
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
    
    register typename CTypeHolderCollection::TBaseType  _pE;
    register bool bTestResultGlobal = false;
    int mipmapShift_nIndex_Volume[FirstSubLevel_Log2Subdiv];	memset(mipmapShift_nIndex_Volume, -1, sizeof(mipmapShift_nIndex_Volume));
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____011);
	
    test_these_coords__011: 	
      COMPUTE_CURBOX_MINZ_MAXZ____011();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__011, RayTrace____011);      
    } 
    end__: 
    return bTestResultGlobal;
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
    
    register typename CTypeHolderCollection::TBaseType  _pE;
    register bool bTestResultGlobal = false;
    int mipmapShift_nIndex_Volume[FirstSubLevel_Log2Subdiv];	memset(mipmapShift_nIndex_Volume, -1, sizeof(mipmapShift_nIndex_Volume));
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____010);
	
    test_these_coords__010: 	
      COMPUTE_CURBOX_MINZ_MAXZ____010();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__010, RayTrace____010);      
    } 
    end__: 
    return bTestResultGlobal;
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
    
    register typename CTypeHolderCollection::TBaseType  _pE;
    register bool bTestResultGlobal = false;
    int mipmapShift_nIndex_Volume[FirstSubLevel_Log2Subdiv];	memset(mipmapShift_nIndex_Volume, -1, sizeof(mipmapShift_nIndex_Volume));
    
    RAYTRACE_DECLARE_VARIABLES____2();

    for ( ; currentSearchZ <= maxZ && currentSearchZ <= renderingData.currentFoundZ ; NNNN++)
    {
      if (currentSearchZ >= mipmapShift_fPreviousMaxZ)
	currentSearchZ = mipmapShift_fPreviousMaxZ;	// if we have gone beyond the maximum filled part of this mipmap box, then skip the whole box
      
      currentBox_maxZ = (currentSearchZ + 0.33);
      CALCULATE_INT_POS();      
      solidAngleRadius = (  (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA ) ) 	      / Sub____EdgeSize;
      ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK( ; , bTestResultGlobal , RayTrace____001);
	
    test_these_coords__001: 	
      COMPUTE_CURBOX_MINZ_MAXZ____001();
      
      if (currentBox_maxZ <= currentSearchZ) 
	goto end__;

      POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY____BRIDGE_PTR() , test_these_coords__001, RayTrace____001);      
    } 
    end__: 
    return bTestResultGlobal;
  }



};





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

#include "cuboidcontainer_dyn.h"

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
    int N, 					// space dimension, MUST BE 3 for now
    typename CTypeHolder,			// base type of the VERY FINAL contained element, must be encapsulated into either CPtrTypeHolder or CPlainTypeHolder, see [#include "base.h"]
    typename CTypeHolderCollection,		// base type of the collection container for THE VERY FINAL contained elements, must be encapsulated into either CPtrTypeHolder or CPlainTypeHolder, see [#include "base.h"]
						// if no collection is needed but rather the final item itself, then CTypeHolder and CTypeHolderCollection should be the same
    typename TColor, typename TDensity		// the color
    >
class CCuboidVolumeContainer_Dyn_Final_Ptr:
  public CCuboidVolumeContainer_Dyn<TSize, N, CTypeHolderCollection, true, TColor, TDensity>
{
public:
  CCuboidVolumeContainer_Dyn_Final_Ptr(TSize nContainingBoxEdgeSize, TSize FirstSubLevel_EdgeSize)
  : CCuboidVolumeContainer_Dyn<TSize, N, CTypeHolderCollection, true, TColor, TDensity>(nContainingBoxEdgeSize, FirstSubLevel_EdgeSize)
  {
    memset(&this->m_elements[0], 0, sizeof(typename CTypeHolderCollection::TBaseType) * this->m_FirstSubLevel_ElementCount_Overall);
  }
  
  typedef CCuboidVolumeContainer_Dyn<TSize, N, CTypeHolderCollection, true, TColor, TDensity> TParent;
  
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
    if (bCoordinatesAreInWorldCoordinates)
    {
      typename TParent::TIntCoordinates coordinatesInMyframe = elementCoordinates / ____FirstSubLevel_EdgeSize;
      register typename CTypeHolder::TBaseType  &  e = this->m_elements[cml::dot(this->m_coordinatesToIndex, coordinatesInMyframe)];
      if (!e)
	e = new typename CTypeHolder::TNonPtrType();
      e->push_back(element);
    } // if (bCoordinatesAreInWorldCoordinates)
    else
    {
      register typename CTypeHolder::TBaseType  &  e = this->m_elements[cml::dot(this->m_coordinatesToIndex, elementCoordinates)];
      if (!e)
	e = new typename CTypeHolder::TNonPtrType();
      e->push_back(element);
    } // if (bCoordinatesAreInWorldCoordinates) else
  }  
};



template<
    typename TSize, 			
    int N, 					// space dimension, MUST BE 3 for now
    typename CTypeHolder,			// base type of the VERY FINAL contained element, must be encapsulated into either CPtrTypeHolder or CPlainTypeHolder, see [#include "base.h"]
    typename CTypeHolderCollection,		// base type of the collection container for THE VERY FINAL contained elements, must be encapsulated into either CPtrTypeHolder or CPlainTypeHolder, see [#include "base.h"]
						// if no collection is needed but rather the final item itself, then CTypeHolder and CTypeHolderCollection should be the same
    typename TColor, typename TDensity		// the color
    >
class CCuboidVolumeContainer_Dyn_Final_Plain:
  public CCuboidVolumeContainer_Dyn<TSize, N, CTypeHolderCollection, true, TColor, TDensity>
{
public:
  CCuboidVolumeContainer_Dyn_Final_Plain(TSize nContainingBoxEdgeSize, TSize FirstSubLevel_EdgeSize)
  : CCuboidVolumeContainer_Dyn<TSize, N, CTypeHolderCollection, true, TColor, TDensity>(nContainingBoxEdgeSize, FirstSubLevel_EdgeSize)
  {}
  
  typedef CCuboidVolumeContainer_Dyn<TSize, N, CTypeHolderCollection, true, TColor, TDensity> TParent;
  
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
    if (bCoordinatesAreInWorldCoordinates)
    {
      typename TParent::TIntCoordinates coordinatesInMyframe = elementCoordinates / ____FirstSubLevel_EdgeSize;
      register unsigned int nImmediateSubItemIndex = cml::dot(this->m_coordinatesToIndex, coordinatesInMyframe);
      //if (!this->m_elements[nImmediateSubItemIndex])
      //  this->m_elements[nImmediateSubItemIndex] = new typename CTypeHolder::TNonPtrType();
      this->m_elements[nImmediateSubItemIndex].push_back(element);
    } // if (bCoordinatesAreInWorldCoordinates)
    else
    {
      register unsigned int nImmediateSubItemIndex = cml::dot(this->m_coordinatesToIndex, elementCoordinates);
      //if (!this->m_elements[nImmediateSubItemIndex])
      //  this->m_elements[nImmediateSubItemIndex] = new typename CTypeHolder::TNonPtrType();
      this->m_elements[nImmediateSubItemIndex].push_back(element);
    } // if (bCoordinatesAreInWorldCoordinates) else
  }  
};




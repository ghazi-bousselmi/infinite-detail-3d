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

#include "base.h"
#include "containertree_dynamic.h"

template<
    typename TSize, 			
    typename TFloat,
    int N, 					// space dimension, MUST BE 3 for now
    typename CTypeHolder,			// base type of the contained element, must be encapsulated into either CPtrTypeHolder or CPlainTypeHolder, see [#include "base.h"]
    bool bIsFinalContainer,			// is this a final container ? meaning that the elements it contains are not containers themselves, but rather final items
    typename TColor, typename TDensity		// the color
    >
class CCuboidVolumeContainer_Dyn:
  public CContainerTree_Dyn_Col<typename CTypeHolder::TBaseType, N, TColor, TDensity>
{
public:
  //TSize	m_edgeSizeOverall;
  //TSize	m_FirstSubLevel_EdgeSize;	// per Edge (1 dimension)
  
  int	m_FirstSubLevel_Log2Subdiv;				// per Edge (1 dimension)
  int	m_FirstSubLevel_Log2Subdiv_2;
  int	m_FirstSubLevel_ElementCount;				// per Edge (1 dimension)
  int	m_FirstSubLevel_ElementCount_Overall;			// volume (m_FirstSubLevel_ElementCount ^ N)

public:
  explicit CCuboidVolumeContainer_Dyn(TSize nContainingBoxEdgeSize, TSize FirstSubLevel_EdgeSize, const cml::vector<int, cml::fixed<N> >& myCoordinates)
  {
    m_myCoordinates = myCoordinates; 
    m_FirstSubLevel_Log2Subdiv		= GetLog2Subdiv(nContainingBoxEdgeSize, FirstSubLevel_EdgeSize);
    m_FirstSubLevel_Log2Subdiv_2	= m_FirstSubLevel_Log2Subdiv * 2;
    //m_FirstSubLevel_EdgeSize		= FirstSubLevel_EdgeSize;
    //m_edgeSizeOverall			= (FirstSubLevel_EdgeSize) * (1 << m_FirstSubLevel_Log2Subdiv);
        
    for (int i = 0; i < N ; i++)
    {
      m_coordinatesToIndex[i]	= 1 << (this->m_FirstSubLevel_Log2Subdiv * i);
    }

    
    m_FirstSubLevel_ElementCount = 1 << m_FirstSubLevel_Log2Subdiv;
    m_FirstSubLevel_ElementCount_Overall = 1;
    for (int i = 0; i < N ; i++)
      m_FirstSubLevel_ElementCount_Overall *= m_FirstSubLevel_ElementCount;

    this->resize(m_FirstSubLevel_Log2Subdiv);
  }
  
  inline static int GetLog2Subdiv(TSize nContainingBoxEdgeSize, TSize FirstSubLevel_EdgeSize)
  {
    int edgeSizeOverall	= FirstSubLevel_EdgeSize;
    int Log2Subdiv = 0;    
    while (edgeSizeOverall < nContainingBoxEdgeSize)
    {
      edgeSizeOverall *= 2;
      Log2Subdiv++;
    }
    return Log2Subdiv;
  }
  inline static int GetElementCountPerEdge(TSize nContainingBoxEdgeSize, TSize FirstSubLevel_EdgeSize)
  {
    return 1 << GetLog2Subdiv(nContainingBoxEdgeSize, FirstSubLevel_EdgeSize);
  }
  
  
public:

  //////////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////////
  // The next is an interface dealing with management and search of items 
  // Actually the functions are inline, and should have the exact same signature on all objects that 
  // are susceptible to be used as Contained-types
  //////////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////////
  enum { m_bIsFinalContainer = bIsFinalContainer };
  
  typedef cml::vector<TSize, cml::fixed<N> >	TCoordinates;
  typedef cml::vector<TFloat, cml::fixed<N> >	TFloatCoordinates;
  typedef cml::vector<int, cml::fixed<N> >	TIntCoordinates;
  
  TIntCoordinates	m_coordinatesToIndex;
  TIntCoordinates	m_myCoordinates;	// my coordinates in the frame of the main container,
						// i.e.: starting from (0, 0, 0...) and multiple of "nContainingBoxEdgeSize"
  //////////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////////
};



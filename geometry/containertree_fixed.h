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

// for testing
#include <stdio.h>
#include <stdlib.h>

#include <cml/cml.h>
#include <cml/vector.h>
#include <cml/vector/fixed.h>

#include "volume.h"

template<class ContainedElement, int Size>
struct CStaticVector
{
public:  
  inline unsigned int size()                               { return Size; }
  inline       ContainedElement& operator [] (int i)       { return m_Elements[i]; }
  inline const ContainedElement& operator [] (int i) const { return m_Elements[i]; }
  
protected:
  ContainedElement 	m_Elements[Size];
}
__attribute__((packed));

template<typename ContainedElement, 
	 int N, 		// N = SpaceDimentionality, must be >= 1
	 int Log2Subdiv		// should be between 1 and 4
    >
class CContainerTree_Fixed
{
public:
  enum { m_ElementsCount________ = 
	    (N >= 1 ? (1 << Log2Subdiv) : 1) 
	  * (N >= 2 ? (1 << Log2Subdiv) : 1) 
	  * (N >= 3 ? (1 << Log2Subdiv) : 1) 
	  * (N >= 4 ? (1 << Log2Subdiv) : 1)
	  * (N >= 5 ? (1 << Log2Subdiv) : 1)
       };
  //CStaticVector<ContainedElement, m_ElementsCount________>    m_elements;
  ContainedElement	m_elements[m_ElementsCount________];
};


template<typename Element, typename ContainedElement, int N, int Log2Subdiv>
class CContainerTree_Fixed_C: 
    public CContainerTree_Fixed<ContainedElement, N, Log2Subdiv>,
    public CVolume_C<Element, N>
{
};

template<typename Element, typename ContainedElement, int N, int Log2Subdiv>
class CContainerTree_Fixed_R: 
    public CContainerTree_Fixed<ContainedElement, N, Log2Subdiv>,
    public CVolume_R<Element>
{
};

template<typename Element, typename ContainedElement, int N, int Log2Subdiv>
class CContainerTree_Fixed_CR: 
    public CContainerTree_Fixed<ContainedElement, N, Log2Subdiv>,
    public CVolume_CR<Element, N>
{
};

template<typename ContainedElement, int N, int Log2Subdiv, typename TColor, typename TDensity>
class CContainerTree_Fixed_Col: 
    public CContainerTree_Fixed<ContainedElement, N, Log2Subdiv>,
    public CVolume_Col<TColor, TDensity>
{
};

template<typename Element, typename ContainedElement, int N, int Log2Subdiv, typename TColor, typename TDensity>
class CContainerTree_Fixed_CCol: 
    public CContainerTree_Fixed<ContainedElement, N, Log2Subdiv>,
    public CVolume_CCol<Element, N, TColor, TDensity>
{
};

template<typename Element, typename ContainedElement, int N, int Log2Subdiv, typename TColor, typename TDensity>
class CContainerTree_Fixed_RCol: 
    public CContainerTree_Fixed<ContainedElement, N, Log2Subdiv>,
    public CVolume_RCol<Element, TColor, TDensity>
{
};

template<typename Element, typename ContainedElement, int N, int Log2Subdiv, typename TColor, typename TDensity>
class CContainerTree_Fixed_CRC: 
    public CContainerTree_Fixed<ContainedElement, N, Log2Subdiv>,
    public CVolume_CRC<Element, N, TColor, TDensity>
{
};


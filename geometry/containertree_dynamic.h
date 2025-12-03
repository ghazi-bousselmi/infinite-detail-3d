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

template<typename ContainedElement, int N>
class CContainerTree_Dyn
{
public:
  explicit CContainerTree_Dyn(int Log2Subdiv = 0)
  {
    resize(Log2Subdiv);
  }
  void resize(int Log2Subdiv)
  {
    m_Log2Subdiv = Log2Subdiv;
    unsigned int k = 1 << Log2Subdiv;
    unsigned int n = 1;
    for (int i = 0; i < N; i++)
      n = n * k;
    m_elements.resize(n);
  }
public:
  int 	m_Log2Subdiv;
  std::vector<ContainedElement>	m_elements;
};


template<typename Element, typename ContainedElement, int N>
class CContainerTree_Dyn_C: 
    public CContainerTree_Dyn<ContainedElement, N>,
    public CVolume_C<Element, N>
{
};

template<typename Element, typename ContainedElement, int N>
class CContainerTree_Dyn_R: 
    public CContainerTree_Dyn<ContainedElement, N>,
    public CVolume_R<Element>
{
};

template<typename Element, typename ContainedElement, int N>
class CContainerTree_Dyn_CR: 
    public CContainerTree_Dyn<ContainedElement, N>,
    public CVolume_CR<Element, N>
{
};

template<typename ContainedElement, int N, typename TColor, typename TDensity>
class CContainerTree_Dyn_Col: 
    public CContainerTree_Dyn<ContainedElement, N>,
    public CVolume_Col<TColor, TDensity>
{
};

template<typename Element, typename ContainedElement, int N, typename TColor, typename TDensity>
class CContainerTree_Dyn_CCol: 
    public CContainerTree_Dyn<ContainedElement, N>,
    public CVolume_CCol<Element, N, TColor, TDensity>
{
};

template<typename Element, typename ContainedElement, int N, typename TColor, typename TDensity>
class CContainerTree_Dyn_RCol: 
    public CContainerTree_Dyn<ContainedElement, N>,
    public CVolume_RCol<Element, TColor, TDensity>
{
};

template<typename Element, typename ContainedElement, int N, typename TColor, typename TDensity>
class CContainerTree_Dyn_CRC: 
    public CContainerTree_Dyn<ContainedElement, N>,
    public CVolume_CRC<Element, N, TColor, TDensity>
{
};



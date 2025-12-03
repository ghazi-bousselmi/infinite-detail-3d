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

#include <cml/cml.h>
#include <cml/vector.h>
#include <cml/vector/fixed.h>

#include "base.h"


struct CVolume
{
}
__attribute__((packed));

template<typename Element, int N>
struct CVolume_C: 
    public CVolume
{
  // the meaning of this center is up to who ever is using it
  cml::vector<Element, cml::fixed<N> >	m_center;
}
__attribute__((packed));

template<typename Element>
struct CVolume_R: 
    public CVolume
{
  // the meaning of this radius is up to who ever is using it
  Element				m_radius;
}
__attribute__((packed));

template<typename TColor, typename TDensity>
struct CVolume_Col: 
    public CVolume
{
  CColored<TColor, TDensity>		m_color;
  inline TColor GetColor() { return this->m_color.m_color; } 
}
__attribute__((packed));

template<typename Element, int N>
struct CVolume_CR: 
    public CVolume_C<Element, N>, 
    public CVolume_R<Element>
{
}
__attribute__((packed));

template<typename Element, int N, typename TColor, typename TDensity>
struct CVolume_CCol: 
    public CVolume_C<Element, N>, 
    public CVolume_Col<TColor, TDensity>
{
}
__attribute__((packed));

template<typename Element, typename TColor, typename TDensity>
struct CVolume_RCol: 
    public CVolume_R<Element>, 
    public CVolume_Col<TColor, TDensity>
{
}
__attribute__((packed));

template<typename Element, int N, typename TColor, typename TDensity>
struct CVolume_CRC: 
    public CVolume_C<Element, N>, 
    public CVolume_R<Element>, 
    public CVolume_Col<TColor, TDensity>
{
}
__attribute__((packed));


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

const int nY_Echo = 20000;

#include <ctime>
#include <ratio>
#include <chrono>
#include <mutex>
#include <list>

#include <cml/cml.h>
#include <cml/vector.h>
#include <cml/vector/fixed.h>

#include <unordered_map>
#include <unordered_set>

#define CUBOID_VERBOSE 0

typedef unsigned long long int ULLI;


#ifndef __in 
#	define __in
#endif
#ifndef __out
#	define __out
#endif
#ifndef __inout
#	define __inout
#endif
#ifndef ASSERT
#   if CUBOID_VERBOSE
#	define CUBOID_ASSERT(x) { if (!(x)) printf("Warning false == #x\n"); }
#   else
#	define CUBOID_ASSERT(x) 
#   endif
#endif

#ifndef max
#	define max(x, y) ((x) > (y) ? (x) : (y))
#endif
#ifndef min
#	define min(x, y) ((x) < (y) ? (x) : (y))
#endif





class CTypeHolder
{
public:
};

template<class T>
class CPtrTypeHolder: public CTypeHolder
{
public:
  typedef T* TBaseType;
  typedef T  TNonPtrType;
};

template<class T>
class CPlainTypeHolder: public CTypeHolder
{
public:
  typedef T TBaseType;
  typedef T TNonPtrType;
};


struct 
CColorRGBA
{
  union
  {
    unsigned int u32;
    struct
    {
      unsigned char r;
      unsigned char g;
      unsigned char b;
      unsigned char a;      
    } c;
    unsigned char v[4];
  };
  
  inline void AddSaturate(const CColorRGBA& o)
  {
    // this can be optimized through MMX
    c.r = (c.r + o.c.r > 255) ? 255 : (c.r + o.c.r);
    c.g = (c.g + o.c.g > 255) ? 255 : (c.g + o.c.g);
    c.b = (c.b + o.c.b > 255) ? 255 : (c.b + o.c.b);
    c.a = (c.a + o.c.a > 255) ? 255 : (c.a + o.c.a);
  }
  inline void AddWeighted(const CColorRGBA& o, double myFactor)
  {
    // this can be optimized through MMX
    c.r = myFactor * c.r + (1.0 - myFactor) * o.c.r ;
    c.g = myFactor * c.g + (1.0 - myFactor) * o.c.g;
    c.b = myFactor * c.b + (1.0 - myFactor) * o.c.b;
    c.a = myFactor * c.a + (1.0 - myFactor) * o.c.a;
  }
  
  inline void SetWeighted(const CColorRGBA& o1, const double& f1, const CColorRGBA& o2, const double& f2)
  {
    // this can be optimized through MMX
    c.r = f1 * o1.c.r + f2 * o2.c.r ;
    c.g = f1 * o1.c.g + f2 * o2.c.g;
    c.b = f1 * o1.c.b + f2 * o2.c.b;
    c.a = f1 * o1.c.a + f2 * o2.c.a;
  }
  
  inline void AddAverage(const CColorRGBA& o)
  {
    // this can be optimized through MMX
    c.r = (c.r + o.c.r) / 2;
    c.g = (c.g + o.c.g) / 2;
    c.b = (c.b + o.c.b) / 2;
    c.a = (c.a + o.c.a) / 2;
  }
  
  inline void Multiply(unsigned char factor)
  {
    c.r = (c.r * factor) / 255;
    c.g = (c.g * factor) / 255;
    c.b = (c.b * factor) / 255;
    c.a = (c.a * factor) / 255;
  }

  inline void Multiply(unsigned short factor)
  {
    c.r = (c.r * factor) / 65535;
    c.g = (c.g * factor) / 65535;
    c.b = (c.b * factor) / 65535;
    c.a = (c.a * factor) / 65535;
  }
  
  inline void Multiply(float factor)
  {
    c.r = (unsigned char)(c.r * factor);
    c.g = (unsigned char)(c.g * factor);
    c.b = (unsigned char)(c.b * factor);
    c.a = (unsigned char)(c.a * factor);
  }
  inline void Multiply(double factor)
  {
    c.r = (unsigned char)(c.r * factor);
    c.g = (unsigned char)(c.g * factor);
    c.b = (unsigned char)(c.b * factor);
    c.a = (unsigned char)(c.a * factor);
  }
  
  inline void push_back(const CColorRGBA& o)
  {
    this->u32 = o.u32;
  }
  
  inline operator bool () 
  {
    return u32;
  }
  
  inline const CColorRGBA& GetColor() const
  {
    return *this;
  }
}
__attribute__((packed));

template<typename TColor, typename TDensity>
struct CColored
{
  inline CColored() { m_density = 0; m_color.u32 = 0; }
  inline const TColor& GetColor() const
  {
    return m_color;
  }
  inline void AddColorDensity(const TColor& c)
  {
    m_density++;
    m_color.AddWeighted(c, (m_density - 1.0) / m_density);
  }
  TColor	m_color;
  TDensity	m_density;
}
__attribute__((packed));



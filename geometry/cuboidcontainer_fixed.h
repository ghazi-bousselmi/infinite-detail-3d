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
#include "containertree_fixed.h"


extern long long int llNSAR;

template<
    typename TSize, 
    typename TFloat,
    int N, 				// space dimension
    int FirstSubLevel_Log2Subdiv,	// the fixed size of the edge subdivision
    typename CTypeHolder,
    bool bIsFinalContainer,		// is this a final container ? meaning that the elements it contains are not containers themselves, but rather final items
    typename TColor, typename TDensity	// the color
    >
class CCuboidVolumeContainer_Fixed: 
    public CContainerTree_Fixed_Col<typename CTypeHolder::TBaseType, N, FirstSubLevel_Log2Subdiv, TColor, TDensity>
{
public:
  enum	{ m_FirstSubLevel_Log2Subdiv 	= FirstSubLevel_Log2Subdiv };									// per Edge (1 dimension)
  enum	{ m_FirstSubLevel_Log2Subdiv_2 	= FirstSubLevel_Log2Subdiv + FirstSubLevel_Log2Subdiv };					// per Edge (1 dimension)
  enum	{ m_FirstSubLevel_Log2Subdiv_3 	= FirstSubLevel_Log2Subdiv + FirstSubLevel_Log2Subdiv + FirstSubLevel_Log2Subdiv };		// per Edge (1 dimension)
  enum	{ m_FirstSubLevel_ElementCount = 1 << FirstSubLevel_Log2Subdiv };		// per Edge (1 dimension)
  enum	{ m_FirstSubLevel_ElementCount_Overall =	(N >= 1 ? (1 << FirstSubLevel_Log2Subdiv) : 1)
						 *	(N >= 2 ? (1 << FirstSubLevel_Log2Subdiv) : 1)
						 *	(N >= 3 ? (1 << FirstSubLevel_Log2Subdiv) : 1)
						 *	(N >= 4 ? (1 << FirstSubLevel_Log2Subdiv) : 1)
						 *	(N >= 5 ? (1 << FirstSubLevel_Log2Subdiv) : 1)
						 // volume (m_FirstSubLevel_ElementCount ^ N)  
	};

public:
  explicit CCuboidVolumeContainer_Fixed(TSize nContainingBoxEdgeSize, TSize FirstSubLevel_EdgeSize, const cml::vector<int, cml::fixed<N> >& myCoordinates)
  {
    m_myCoordinates = myCoordinates; 
    for (int i = 0; i < N+1 ; i++)
    {
      //m_coordinatesToIndex[i]	= 1 << (this->m_FirstSubLevel_Log2Subdiv * i);
      m_minimumFilledCoordinates[i]	= FirstSubLevel_EdgeSize * (1 << this->m_FirstSubLevel_Log2Subdiv);
      m_maximumFilledCoordinates[i]	= -1;
    }
    nContainingBoxEdgeSize = FirstSubLevel_EdgeSize;
    FirstSubLevel_EdgeSize = nContainingBoxEdgeSize;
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
  typedef cml::vector<int, cml::fixed<N+1> >	TIntCoordinates1;
  
  TIntCoordinates	m_myCoordinates			__attribute__ ((aligned (16)));	// my coordinates in the frame of my immediate parent container + coordinates of all my parents, in the same units
											// i.e.: my coordinates in world units = m_myCoordinates * myEdgeSize
  TIntCoordinates1	m_minimumFilledCoordinates	__attribute__ ((aligned (16)));	// in my frame, the my units, so minimum filled coordinates[i] (in world units) = m_myCoordinates[i] * myEdgeSize + m_minimumFilledCoordinates[i] * subEdgeSize
  TIntCoordinates1	m_maximumFilledCoordinates	__attribute__ ((aligned (16)));	// in my frame, the my units, so maximum filled coordinates[i] (in world units) = m_myCoordinates[i] * myEdgeSize + m_maximumFilledCoordinates[i] * subEdgeSize
  //////////////////////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////////////////////
}
__attribute__ ((aligned (16)));



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


template <class Rep, class Period = std::ratio<1> >
class CDurationAccu
{
public:
  CDurationAccu()   { m_count = 0; }
  inline void start()
  {
    //m_mutex.lock();
    m_starts.push_back(std::chrono::high_resolution_clock::now());
    //m_mutex.unlock();
  }
  inline void stop()
  {
    //m_mutex.lock();
    if (m_starts.begin() != m_starts.end())
    {
      m_count ++;
      m_accu += std::chrono::duration_cast<std::chrono::duration<Rep, Period> > ( std::chrono::high_resolution_clock::now() - m_starts.front() );
      m_starts.pop_front();
    }
    //m_mutex.unlock();
  }
  inline int getRec()
  {
    return m_starts.size();
  }
  inline void stop_all()
  {
    //m_mutex.lock();
    while (m_starts.begin() != m_starts.end())
    {
      m_count ++;
      m_accu += std::chrono::duration_cast<std::chrono::duration<Rep, Period> > ( std::chrono::high_resolution_clock::now() - m_starts.front() );
      m_starts.pop_front();
    }
    //m_mutex.unlock();
  }
  inline std::chrono::duration<Rep, Period> get()
  {
    return m_accu;
  }
  inline int getCount()
  {
    return m_count;
  }
  inline void clear()
  {
    m_count = 0;
    m_accu = std::chrono::duration<Rep, Period>();
    m_starts.clear();
  }
  
protected:
  int m_count;
  std::recursive_mutex	m_mutex;
  std::chrono::duration<Rep, Period>	m_accu;
  std::list<std::chrono::time_point<std::chrono::high_resolution_clock, std::chrono::duration<Rep, Period> > >	m_starts;
};

extern CDurationAccu<double, std::ratio<1> > durations[6][8];

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#define START_CLOCK(level, index)						\
      /* durations[level][index].start(); */
#define STOP_CLOCK(level, index)						\
      /* durations[level][index].stop(); */






#define MIPMAP_SHIFT(shift, x, y, z) ( ( (x) >> (shift) ) | ( ((y) >> (shift)) << (FirstSubLevel_Log2Subdiv - (shift)) ) | ( ((z) >> (shift)) << (FirstSubLevel_Log2Subdiv + FirstSubLevel_Log2Subdiv - (shift) - (shift) ) ) )




#define COMPUTE_P0_n_deltaP()							\
    START_CLOCK(level, 0);							\
    float fFirstSubLevel_ElementCount = this->m_FirstSubLevel_ElementCount;	\
    asm volatile (								\
      "movss	(%[Sub____EdgeSize]), %%xmm1;"					\
      "movaps	(%[myCoordinates]), %%xmm2;"					\
      "movups	(%[AP]), %%xmm3;"						\
      "movups	(%[LOS]), %%xmm4;"						\
      "movss	(%[fFirstSubLevel_ElementCount]), %%xmm5;"			\
										\
      "movsldup	%%xmm1, %%xmm1;"						\
      "movddup	%%xmm1, %%xmm1;"	/* Sub____EdgeSize */			\
										\
      "movsldup	%%xmm5, %%xmm5;"						\
      "movddup	%%xmm5, %%xmm5;"	/* fFirstSubLevel_ElementCount */	\
										\
      "divps	%%xmm1, %%xmm4;"						\
      "movaps	%%xmm4, (%[deltaP]);"						\
										\
      "divps	%%xmm1, %%xmm3;"						\
      "cvtdq2ps %%xmm2, %%xmm2;"						\
      "mulps    %%xmm5, %%xmm2;"						\
      "subps	%%xmm2, %%xmm3;"						\
      "movaps	%%xmm3, (%[P0]);"						\
      : "=X" (P0), "=X" (deltaP)						\
      : [P0] "li" (P0), [deltaP] "li" (deltaP), 				\
	[Sub____EdgeSize] "li" (&Sub____EdgeSize), 				\
	[myCoordinates]   "li" (&this->m_myCoordinates[0]), 			\
	[AP]              "li" (&alternateSpacePoint[0]), 			\
	[LOS]             "li" (&renderingData.cameraRay->lineOfSight[0]),	\
	[fFirstSubLevel_ElementCount] "li" (&fFirstSubLevel_ElementCount)	\
      : "xmm1", "xmm2", "xmm3", "xmm4", "xmm5" );				\
    STOP_CLOCK(level, 0);



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////




#define COMPUTE_FULL_MINZ_MAXZ____PREFIX()														\
      START_CLOCK(level, 1);																\
      asm volatile (																	\
	"movss		(%[minZ]),	%%xmm3;"													\
	"movss		(%[maxZ]),	%%xmm4;"													\
																			\
	"movaps		(%[myCoodinateMinFilled]), %%xmm1;"	/*  min filled */									\
	"movaps		(%[myCoodinateMaxFilled]), %%xmm2;"	/*  max filled */									\
	"cvtdq2ps	%%xmm1,		%%xmm1;"		/*  min filled */									\
	"cvtdq2ps	%%xmm2,		%%xmm2;"		/*  max filled */									\
																			\
	"movaps		(%[P0]),	%%xmm5;"													\
	"subps		%%xmm5,		%%xmm1;"		/*  min filled - P0 */									\
	"subps		%%xmm5,		%%xmm2;"		/*  max filled - P0 */									\
																			\
	"movaps		(%[deltaP]),	%%xmm5;"													\
	"divps		%%xmm5,		%%xmm1;"		/*  ( min filled - P0 ) / deltaP */							\
	"divps		%%xmm5,		%%xmm2;"		/*  ( max filled - P0 ) / deltaP */							\
																			\
	"movaps		%%xmm1, 	%%xmm5;"													\
	"minps		%%xmm2, 	%%xmm1;"		/*  MIN [ ( min filled - P0 ) / deltaP ; ( max filled - P0 ) / deltaP ] */		\
	"maxps		%%xmm5, 	%%xmm2;"		/*  MAX [ ( min filled - P0 ) / deltaP ; ( max filled - P0 ) / deltaP ] */

#define COMPUTE_FULL_MINZ_MAXZ____X()															\
	"maxss		%%xmm1, 	%%xmm3;"		/*  the biggest min */									\
	"minss		%%xmm2,		%%xmm4;"		/*  the smallest max */
	
#define COMPUTE_FULL_MINZ_MAXZ____Y()															\
	"movshdup	%%xmm1, 	%%xmm5;"													\
	"maxss		%%xmm5, 	%%xmm3;"		/*  the biggest min */									\
	"movshdup	%%xmm2, 	%%xmm5;"													\
	"minss		%%xmm5, 	%%xmm4;"		/*  the smallest max */
	
#define COMPUTE_FULL_MINZ_MAXZ____Z()															\
	"movhlps	%%xmm1, 	%%xmm5;"													\
	"maxss		%%xmm5, 	%%xmm3;"		/*  the biggest min */									\
	"movhlps	%%xmm2, 	%%xmm5;"													\
	"minss		%%xmm5, 	%%xmm4;"		/*  the smallest max */
	
#define COMPUTE_FULL_MINZ_MAXZ____POSTFIX()														\
	"movss		%%xmm3, 	(%[minZ]);"													\
	"movss		%%xmm4, 	(%[maxZ]);"													\
																			\
	: "=X" (minZ), "=X" (maxZ)															\
	: [P0] "li" (&P0), [deltaP] "li" (&deltaP), 													\
	  [minZ] "li" (&minZ), [maxZ] "li" (&maxZ), 													\
	  [minZ_] "r" (minZ), [maxZ_] "r" (maxZ), 	/* these are necessary, it seems that the initial value is not committed to memory, but later */\
	  [myCoodinateMinFilled] "li" (&(this->m_minimumFilledCoordinates[0])), 									\
	  [myCoodinateMaxFilled] "li" (&(this->m_maximumFilledCoordinates[0]))										\
	: "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"													\
      );																		\
      STOP_CLOCK(level, 1);

#define COMPUTE_FULL_MINZ_MAXZ____111()			/**/		{					\
	COMPUTE_FULL_MINZ_MAXZ____PREFIX()									\
	COMPUTE_FULL_MINZ_MAXZ____X()										\
	COMPUTE_FULL_MINZ_MAXZ____Y()										\
	COMPUTE_FULL_MINZ_MAXZ____Z()										\
	COMPUTE_FULL_MINZ_MAXZ____POSTFIX()									\
        }  /**/

#define COMPUTE_FULL_MINZ_MAXZ____110()			/**/		{					\
	if ( this->m_minimumFilledCoordinates[2] > P0[2] || this->m_maximumFilledCoordinates[2] < P0[2] )	\
	  return false;												\
        COMPUTE_FULL_MINZ_MAXZ____PREFIX()									\
	COMPUTE_FULL_MINZ_MAXZ____X()										\
	COMPUTE_FULL_MINZ_MAXZ____Y()										\
	COMPUTE_FULL_MINZ_MAXZ____POSTFIX()									\
        }  /**/

#define COMPUTE_FULL_MINZ_MAXZ____101()			/**/		{					\
	if ( this->m_minimumFilledCoordinates[1] > P0[1] || this->m_maximumFilledCoordinates[1] < P0[1] )	\
	  return false;												\
        COMPUTE_FULL_MINZ_MAXZ____PREFIX()									\
	COMPUTE_FULL_MINZ_MAXZ____X()										\
	COMPUTE_FULL_MINZ_MAXZ____Z()										\
	COMPUTE_FULL_MINZ_MAXZ____POSTFIX()									\
        }  /**/

#define COMPUTE_FULL_MINZ_MAXZ____100()			/**/		{					\
	if ( this->m_minimumFilledCoordinates[1] > P0[1] || this->m_maximumFilledCoordinates[1] < P0[1] )	\
	  return false;												\
	if ( this->m_minimumFilledCoordinates[2] > P0[2] || this->m_maximumFilledCoordinates[2] < P0[2] )	\
	  return false;												\
        COMPUTE_FULL_MINZ_MAXZ____PREFIX()									\
	COMPUTE_FULL_MINZ_MAXZ____X()										\
	COMPUTE_FULL_MINZ_MAXZ____POSTFIX()									\
        }  /**/

#define COMPUTE_FULL_MINZ_MAXZ____011()			/**/		{					\
        if ( this->m_minimumFilledCoordinates[0] > P0[0] || this->m_maximumFilledCoordinates[0] < P0[0] )	\
	  return false;												\
	COMPUTE_FULL_MINZ_MAXZ____PREFIX()									\
	COMPUTE_FULL_MINZ_MAXZ____Y()										\
	COMPUTE_FULL_MINZ_MAXZ____Z()										\
	COMPUTE_FULL_MINZ_MAXZ____POSTFIX()									\
        }  /**/

#define COMPUTE_FULL_MINZ_MAXZ____010()			/**/		{					\
	if ( this->m_minimumFilledCoordinates[0] > P0[0] || this->m_maximumFilledCoordinates[0] < P0[0] )	\
	  return false;												\
	if ( this->m_minimumFilledCoordinates[2] > P0[2] || this->m_maximumFilledCoordinates[2] < P0[2] )	\
	  return false;												\
        COMPUTE_FULL_MINZ_MAXZ____PREFIX()									\
	COMPUTE_FULL_MINZ_MAXZ____Y()										\
	COMPUTE_FULL_MINZ_MAXZ____POSTFIX()									\
        }  /**/

#define COMPUTE_FULL_MINZ_MAXZ____001()			/**/		{					\
	if ( this->m_minimumFilledCoordinates[0] > P0[0] || this->m_maximumFilledCoordinates[0] < P0[0] )	\
	  return false;												\
	if ( this->m_minimumFilledCoordinates[1] > P0[1] || this->m_maximumFilledCoordinates[1] < P0[1] )	\
	  return false;												\
	COMPUTE_FULL_MINZ_MAXZ____PREFIX()									\
	COMPUTE_FULL_MINZ_MAXZ____Z()										\
	COMPUTE_FULL_MINZ_MAXZ____POSTFIX()									\
        }  /**/


#define COMPUTE_FULL_MINZ_MAXZ____XXX()			\
  /**/							\
  {							\
    if ( ((unsigned int*)deltaP)[0] != 0 )		\
    {							\
      if ( ((unsigned int*)deltaP)[1] != 0 )		\
      {							\
	if ( ((unsigned int*)deltaP)[2] != 0 )		\
	  COMPUTE_FULL_MINZ_MAXZ____111()		\
	else						\
	  COMPUTE_FULL_MINZ_MAXZ____110()		\
      }							\
      else						\
      {							\
	if ( ((unsigned int*)deltaP)[2] != 0 )		\
	  COMPUTE_FULL_MINZ_MAXZ____101()		\
	else						\
	  COMPUTE_FULL_MINZ_MAXZ____100()		\
      }							\
    }							\
    else						\
    {							\
      if ( ((unsigned int*)deltaP)[1] != 0 )		\
      {							\
	if ( ((unsigned int*)deltaP)[2] != 0 )		\
	  COMPUTE_FULL_MINZ_MAXZ____011()		\
	else						\
	  COMPUTE_FULL_MINZ_MAXZ____010()		\
      }							\
      else						\
      {							\
	if ( ((unsigned int*)deltaP)[2] != 0 )		\
	  COMPUTE_FULL_MINZ_MAXZ____001()		\
	else						\
	  return false;					\
      }							\
    }							\
  }	  /**/


#define VALIDAT_FULL_MINZ_MAXZ()			\
  {							\
    if (minZ > maxZ)					\
    {							\
      return false;					\
    }							\
  }


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



#define CALCULATE_INT_POS()											\
      /*/////////////////////////////////////////////////////////////////////////////////////////		\
      // Calculate the atomic position (not necessarily an atom, but it is a final item of mine)		\
      ////////////////////////////////////////////////////////////////////////////////////////// */		\
      START_CLOCK(level, 2);											\
      asm volatile (												\
	"movss		(%[currentBox_maxZ]), %%xmm1;"								\
	"movsldup	%%xmm1, %%xmm1;"									\
	"movddup	%%xmm1, %%xmm1;"									\
	"mulps		(%[deltaP]), %%xmm1;"									\
	"addps		(%[P0]), %%xmm1;"									\
	"cvttps2dq 	%%xmm1, %%xmm1;"									\
														\
	"pxor 		%%xmm2, %%xmm2;"									\
	"pmaxsd 	%%xmm2, %%xmm1;"									\
	"pminsd 	(%[maxCoords]), %%xmm1;"								\
	"movaps		%%xmm1, (%[pos]);"									\
	: "=X" (pos)												\
	: [P0] "li" (P0), [deltaP] "li" (deltaP), 								\
	  [currentBox_maxZ] "li" (&currentBox_maxZ), 								\
	  [pos] "li" (&pos), [maxCoords] "r" (&maxCoords)							\
	: "xmm1", "xmm2"											\
      );													\
      STOP_CLOCK(level, 2);



#define LOG_POINTS_AND_Z(state)																					\
	  if ( false	&&	renderingData.cameraRay->spacePoint[1] == nY_Echo)												\
	  {																							\
	    float P1[3]  = { P0[0] + currentBox_minZ * deltaP[0], P0[1] + currentBox_minZ * deltaP[1], P0[2] + currentBox_minZ * deltaP[2] };							\
	    float P2[3]  = { P0[0] + currentBox_maxZ * deltaP[0], P0[1] + currentBox_maxZ * deltaP[1], P0[2] + currentBox_maxZ * deltaP[2] };							\
	    int PI1[3]	 = { (pos[0] >> mipmapShift[0]) << mipmapShift[0], (pos[1] >> mipmapShift[0]) << mipmapShift[0], (pos[2] >> mipmapShift[0]) << mipmapShift[0] };			\
	    int PI2[3]	 = { ((pos[0] >> mipmapShift[0])+1) << mipmapShift[0], ((pos[1] >> mipmapShift[0])+1) << mipmapShift[0], ((pos[2] >> mipmapShift[0])+1) << mipmapShift[0] };		\
	    float PId1[3] = { min(P1[0]-PI1[0], PI2[0]-P1[0]), min(P1[1]-PI1[1], PI2[1]-P1[1]), min(P1[2]-PI1[2], PI2[2]-P1[2]) };								\
	    float PId2[3] = { min(P2[0]-PI1[0], PI2[0]-P2[0]), min(P2[1]-PI1[1], PI2[1]-P2[1]), min(P2[2]-PI1[2], PI2[2]-P2[2]) };								\
	    /**/																						\
	    printf(#state ":X=%4i; %08X; S=%5i; minZ=%3.1f; maxZ=%4.1f; Z=%5.1f; maxZ=%5.1f; N=(%2i, %i); A=%4.2f C(%3i, %3i, %3i) "								\
	     "P1(%5.2f, %5.2f, %5.2f) P2(%5.2f, %5.2f, %5.2f) PI(%4.1f, %4.1f, %4.1f) PI(%4.1f, %4.1f, %4.1f)\n"										\
	      , 																						\
		   (int)renderingData.cameraRay->spacePoint[0], this, (int)____EdgeSize,													\
		   minZ, maxZ, currentSearchZ, currentBox_maxZ, (int)NNNN, mipmapShift[0],													\
		   (float)solidAngleRadius * Sub____EdgeSize, 																	\
		   (int)alternateSpacePoint[0], (int)alternateSpacePoint[1], (int)alternateSpacePoint[2],											\
		   P1[0], P1[1], P1[2], P2[0], P2[1], P2[2],																	\
		   Sub____EdgeSize*PId1[0], Sub____EdgeSize*PId1[1], Sub____EdgeSize*PId1[2], Sub____EdgeSize*PId2[0], Sub____EdgeSize*PId2[1], Sub____EdgeSize*PId2[2] 			\
		  )  /**/;																					\
	    int nCnt1 = ( PId1[0] < PId1[1] ? ( PId1[0] < PId1[2] ? 0 : 2 ) : ( PId1[1] < PId1[2] ? 1 : 2 ) ) ;											\
	    int nCnt2 = ( PId2[0] < PId2[1] ? ( PId2[0] < PId2[2] ? 0 : 2 ) : ( PId2[1] < PId2[2] ? 1 : 2 ) ) ;											\
	    float p1[3] = { renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt1].delta0[0] + currentBox_minZ * renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt1].A[0],		\
			    renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt1].delta0[1] + currentBox_minZ * renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt1].A[1],		\
			    renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt1].delta0[2] + currentBox_minZ * renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt1].A[2]};	\
	    float p2[3] = { renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt2].delta0[0] + currentBox_maxZ * renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt2].A[0],		\
			    renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt2].delta0[1] + currentBox_maxZ * renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt2].A[1],		\
			    renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt2].delta0[2] + currentBox_maxZ * renderingData.cameraRay->lineOfSight_delta_DConst[0][nCnt2].A[2]};	\
	    printf("    [ %c ] = A1(%5.2f, %5.2f, %5.2f)    [ %c ] = A2(%5.2f, %5.2f, %5.2f)\n", 'X' + nCnt1, (float)p1[0], (float)p1[1], (float)p1[2],  'X' + nCnt2, (float)p2[0], (float)p2[1], (float)p2[2] );\
	  }																				


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



#define COMPUTE_CURBOX_MINZ_MAXZ____PREFIX()																						\
	  START_CLOCK(level, 3);																							\
	  asm volatile (																								\
	    "movss	(%[maxZ]), %%xmm3;"																						\
	    "movss	(%[minZ]), %%xmm4;"																						\
																											\
	    "movaps	(%[pos]), %%xmm1;"																						\
	    "psrld	(%[mipmapShift]), %%xmm1;"																					\
	    "pslld	(%[mipmapShift]), %%xmm1;"																					\
	    "cvtdq2ps	%%xmm1, %%xmm1;"		/* load x, y, z, and shift right, then left ==> HIGHMASK_MIPMAP(pos.., mipmapShift) */										\
																											\
	    "subps	(%[P0]), %%xmm1;"		/* HIGHMASK_MIPMAP(POS) - P0 */																	\
																											\
	    "mov	$1, %%eax;"																							\
	    "movb	(%[mipmapShift]), %%cl;"																					\
	    "shl	%%cl, %%eax;"																							\
	    "cvtsi2ss	%%eax, %%xmm2;"																							\
	    "movsldup	%%xmm2, %%xmm2;"																						\
	    "movddup	%%xmm2, %%xmm2;"		/* load (1 << mipmapShift), and duplicate */															\
																											\
	    "addps	%%xmm1, %%xmm2;"		/* HIGHMASK_MIPMAP(POS) - P0 + (1 << mipmapShift) */														\
																											\
	    "movaps	(%[deltaP]), %%xmm5;"																						\
	    "divps	%%xmm5, %%xmm1;"		/* ((HIGHMASK_MIPMAP(POS) - P0) / deltaP_NotNull */														\
	    "divps	%%xmm5, %%xmm2;"		/* ((HIGHMASK_MIPMAP(POS) - P0 + (1 << mipmapShift)) / deltaP_NotNull */											\
																											\
	    "movups	%%xmm1, %%xmm5;"		/* backup */																			\
	    "maxps	%%xmm2, %%xmm1;"		/* MAX [    ((HIGHMASK_MIPMAP(POS) - P0) / deltaP_NotNull       ;;;         ((HIGHMASK_MIPMAP(POS) - P0 + (1 << mipmapShift)) / deltaP_NotNull   ] */		\
	    "minps	%%xmm5, %%xmm2;"		/* MIN [    ((HIGHMASK_MIPMAP(POS) - P0) / deltaP_NotNull       ;;;         ((HIGHMASK_MIPMAP(POS) - P0 + (1 << mipmapShift)) / deltaP_NotNull   ] */


#define COMPUTE_CURBOX_MINZ_MAXZ____X()																							\
	    "minss	%%xmm1, %%xmm3;"		/* the smallest MAX */																		\
	    "maxss	%%xmm2, %%xmm4;"		/* the biggest  MIN */
	    
#define COMPUTE_CURBOX_MINZ_MAXZ____Y()																							\
	    "movshdup	%%xmm1, %%xmm5;"																						\
	    "minss	%%xmm5, %%xmm3;"		/* the smallest MAX */																		\
	    "movshdup	%%xmm2, %%xmm5;"																						\
	    "maxss	%%xmm5, %%xmm4;"		/* the biggest  MIN */
	    
#define COMPUTE_CURBOX_MINZ_MAXZ____Z()																							\
	    "movhlps	%%xmm1, %%xmm5;"																						\
	    "minss	%%xmm5, %%xmm3;"		/* the smallest MAX */																		\
	    "movhlps	%%xmm2, %%xmm5;"																						\
	    "maxss	%%xmm5, %%xmm4;"		/* the biggest  MIN */
	    
#define COMPUTE_CURBOX_MINZ_MAXZ____POSTFIX()																						\
	    "movss	%%xmm3, (%[currentBox_maxZ]);"																					\
	    "movss	%%xmm4, (%[currentBox_minZ]);"																					\
																											\
	    : "=X" (currentBox_minZ), "=X" (currentBox_maxZ)																				\
	    : [P0] "li" (P0), [deltaP] "li" (deltaP), 																					\
	      [pos] "li" (&pos), [mipmapShift] "li" (&mipmapShift), 																			\
	      [minZ] "li" (&minZ), [maxZ] "li" (&maxZ), 																				\
	      [currentBox_maxZ] "li" (&currentBox_maxZ),																				\
	      [currentBox_minZ] "li" (&currentBox_minZ)																					\
	    : "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "eax", "cl" 																			\
	  );																										\
	  STOP_CLOCK(level, 3);


#define COMPUTE_CURBOX_MINZ_MAXZ____111()		{\
	COMPUTE_CURBOX_MINZ_MAXZ____PREFIX()		\
	COMPUTE_CURBOX_MINZ_MAXZ____X()			\
	COMPUTE_CURBOX_MINZ_MAXZ____Y()			\
	COMPUTE_CURBOX_MINZ_MAXZ____Z()			\
	COMPUTE_CURBOX_MINZ_MAXZ____POSTFIX()		}

#define COMPUTE_CURBOX_MINZ_MAXZ____110()		{\
	COMPUTE_CURBOX_MINZ_MAXZ____PREFIX()		\
	COMPUTE_CURBOX_MINZ_MAXZ____X()			\
	COMPUTE_CURBOX_MINZ_MAXZ____Y()			\
	COMPUTE_CURBOX_MINZ_MAXZ____POSTFIX()		}

#define COMPUTE_CURBOX_MINZ_MAXZ____101()		{\
	COMPUTE_CURBOX_MINZ_MAXZ____PREFIX()		\
	COMPUTE_CURBOX_MINZ_MAXZ____X()			\
	COMPUTE_CURBOX_MINZ_MAXZ____Z()			\
	COMPUTE_CURBOX_MINZ_MAXZ____POSTFIX()		}

#define COMPUTE_CURBOX_MINZ_MAXZ____100()		{\
	COMPUTE_CURBOX_MINZ_MAXZ____PREFIX()		\
	COMPUTE_CURBOX_MINZ_MAXZ____X()			\
	COMPUTE_CURBOX_MINZ_MAXZ____POSTFIX()		}

#define COMPUTE_CURBOX_MINZ_MAXZ____011()		{\
	COMPUTE_CURBOX_MINZ_MAXZ____PREFIX()		\
	COMPUTE_CURBOX_MINZ_MAXZ____Y()			\
	COMPUTE_CURBOX_MINZ_MAXZ____Z()			\
	COMPUTE_CURBOX_MINZ_MAXZ____POSTFIX()		}

#define COMPUTE_CURBOX_MINZ_MAXZ____010()		{\
	COMPUTE_CURBOX_MINZ_MAXZ____PREFIX()		\
	COMPUTE_CURBOX_MINZ_MAXZ____Y()			\
	COMPUTE_CURBOX_MINZ_MAXZ____POSTFIX()		}

#define COMPUTE_CURBOX_MINZ_MAXZ____001()		{\
	COMPUTE_CURBOX_MINZ_MAXZ____PREFIX()		\
	COMPUTE_CURBOX_MINZ_MAXZ____Z()			\
	COMPUTE_CURBOX_MINZ_MAXZ____POSTFIX()		}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



// the MIPMAP_ZOOM_OUT_of_0_POST_PROCESS is used in type plain-final, to return true if we could not directly hit an atom in the last mipmapShift of size 1
#define ZOOM_IN_OUT_MIPMAP_VOLUMIC_CHECK(	MIPMAP_ZOOM_OUT_of_0_POST_PROCESS, bTestResultGlobal, Function	)											\
     																			\
      START_CLOCK(level, 4);																	\
      if (	mipmapShift[0] == 0																\
	&&	currentSearchZ >= mipmapShift_fPreviousMaxZ )													\
      {																				\
	  mipmapShift[0] = 1;	/* we have just went over the size of the previous partially filled box, after testing atomic children, just zoom out	*/	\
	  MIPMAP_ZOOM_OUT_of_0_POST_PROCESS ;															\
      }																				\
																				\
      solidAngleRadius = (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA );    						\
																				\
      if ( mipmapShift[0] > 0 )																	\
      {																				\
	mipmapShift_nIndex = MIPMAP_SHIFT(mipmapShift[0], pos[0], pos[1], pos[2]);										\
	register int nMaxFilled = (m_mipmapPresence[ mipmapShift[0] ][ mipmapShift_nIndex ] >> 4); /* 1 based */									\
	register int nMinFilled = (m_mipmapPresence[ mipmapShift[0] ][ mipmapShift_nIndex ] & 15); /* 1 based */									\
	if ( 0 == m_mipmapPresence[ mipmapShift[0] ][ mipmapShift_nIndex ])											\
	{																			\
	  /*///////////////////////////////////////////////////////////////////////////////////////////								\
	  // here we have at least one mipmap cuboid that is empty, namely 'mipmapShift'									\
	  // try to zoom out																	\
	  ////////////////////////////////////////////////////////////////////////////////////////////	*/							\
	  while (	mipmapShift[0] < FirstSubLevel_Log2Subdiv - 1												\
	    &&	0 == m_mipmapPresence[ mipmapShift[0] + 1 ][ (nTmp = MIPMAP_SHIFT((mipmapShift[0] + 1), pos[0], pos[1], pos[2])) ])				\
	  {																			\
	    mipmapShift_nIndex = nTmp;																\
	    mipmapShift[0]++;																	\
	  }																			\
	}																			\
	else 																			\
	{																			\
	  /*///////////////////////////////////////////////////////////////////////////////////////////								\
	  // current mipmap cuboid 'mipmapShift' is NOT empty													\
	  // try to zoom in until we cannot zoom anymore, or we find an empty box										\
	  ////////////////////////////////////////////////////////////////////////////////////////////		*/						\
																				\
	  /*																			\
	   * assume mipmapShift_nIndex_Volume[] initialized with negative values										\
	   * assume ( FirstSubLevel_Log2Subdiv <= 10 )														\
	   * 																			\
	   * 1. the first time ever we encounter this code, all values mipmapShift_nIndex_Volume[] from "mipmapShift[0]" up to "FirstSubLevel_Log2Subdiv-1"	\
	   * 	are negative, thus, the loop will reach up to "FirstSubLevel_Log2Subdiv-1"									\
	   * 2. next, for mipmapShift j > i , mipmapShift_nIndex_Volume[j] cannot change without mipmapShift_nIndex_Volume[i] changing				\
	   * 	thus, we will rely on this and go up to the last changed mipmapShift_nIndex_Volume[]								\
	   * 																			\
	   * */																			\
	  for ( nTmp = mipmapShift[0], nTmp2 = mipmapShift_nIndex ; 												\
		/*nTmp <= FirstSubLevel_Log2Subdiv - 1*/  /**/nTmp <= nMaxFilled - 1/**/	&&	mipmapShift_nIndex_Volume[ nTmp ] != nTmp2 ;		\
	        nTmp++, nTmp2 = MIPMAP_SHIFT(nTmp, pos[0], pos[1], pos[2])											\
	  )																			\
	  {																			\
	    if ( 	0 != m_mipmapPresence[ nTmp ][ nTmp2 ]													\
		&&	solidAngleRadius >= Sub____EdgeSize * (1 << nTmp) )	/* the condition of the solid angle radius is met	*/			\
	    {																			\
	      llNSAR++;																				\
	      for ( ; nTmp <= FirstSubLevel_Log2Subdiv - 1	&&	0 != m_mipmapPresence[ nTmp ][ nTmp2 ]	&&	solidAngleRadius >= Sub____EdgeSize * (1 << nTmp)	\
		    ;	nTmp++, nTmp2 = MIPMAP_SHIFT(nTmp, pos[0], pos[1], pos[2]	)											\
	      )																					\
	      {																					\
		renderingData.color = m_mipmapColor[ nTmp ][ nTmp2 ].m_color;													\
		renderingData.currentFoundZ = currentSearchZ;															\
	      }																					\
	      return true;																			\
 	    }																					\
																				\
	    mipmapShift_nIndex_Volume[ nTmp ] = nTmp2;														\
	    CHECK_CONTAINED_CHILD_VOLUME( nTmp, nTmp2, bTestResultGlobal, Function);										\
	  }																			\
																				\
	  while (																		\
			mipmapShift[0] >= /*nMinFilled*/  (m_mipmapPresence[ mipmapShift[0] ][ mipmapShift_nIndex ] & 15) &&														\
		    	mipmapShift[0] > 1															\
		    && 	solidAngleRadius < Sub____EdgeSize * (1 << (mipmapShift[0]))										\
		    &&	0 != m_mipmapPresence[ mipmapShift[0] ][ mipmapShift_nIndex ]										\
	  )																			\
	  {																			\
	    mipmapShift[0]--;																	\
	    mipmapShift_nIndex = MIPMAP_SHIFT(mipmapShift[0], pos[0], pos[1], pos[2]);	      									\
																				\
	    if (mipmapShift_nIndex_Volume[ mipmapShift[0] ] != mipmapShift_nIndex)										\
	    {																			\
	      mipmapShift_nIndex_Volume[ mipmapShift[0] ] = mipmapShift_nIndex;											\
	      CHECK_CONTAINED_CHILD_VOLUME( mipmapShift[0], mipmapShift_nIndex, bTestResultGlobal, Function);							\
	    }																			\
	  }																			\
																				\
	  if ( 0 != m_mipmapPresence[ mipmapShift[0] ][ mipmapShift_nIndex ] && solidAngleRadius >= Sub____EdgeSize * (1 << mipmapShift[0]) )			\
	  {																			\
	    llNSAR++;		/* the condition of the solid angle radius is met	*/									\
	    renderingData.color = m_mipmapColor[ mipmapShift[0] ][ mipmapShift_nIndex ].m_color;								\
	    renderingData.currentFoundZ = currentSearchZ;													\
	    return true;																	\
	  }																			\
																				\
	}																			\
      } /* if ( mipmapShift > 0), else we will be testing atomic children until we get out the last partially filled box, which is of mipmap size 1 */		\
      STOP_CLOCK(level, 4);





#define ZOOM_IN_OUT_MIPMAP(	MIPMAP_ZOOM_OUT_of_0_POST_PROCESS	)											\
      START_CLOCK(level, 4);																	\
      if (	mipmapShift[0] == 0																\
	&&	currentSearchZ >= mipmapShift_fPreviousMaxZ )													\
      {																				\
	  mipmapShift[0] = 1;	/* we have just went over the size of the previous partially filled box, after testing atomic children, just zoom out	*/	\
	  MIPMAP_ZOOM_OUT_of_0_POST_PROCESS ;															\
      }																				\
																				\
      solidAngleRadius = (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (currentSearchZ) * renderingData.cameraRay->solidAngleRadiusA );    						\
																				\
      if ( mipmapShift[0] > 0 )																	\
      {																				\
	mipmapShift_nIndex = MIPMAP_SHIFT(mipmapShift[0], pos[0], pos[1], pos[2]);										\
	if ( 0 == m_mipmapPresence[ mipmapShift[0] ][ mipmapShift_nIndex ])											\
	{																			\
	  /*///////////////////////////////////////////////////////////////////////////////////////////								\
	  // here we have at least one mipmap cuboid that is empty, namely 'mipmapShift'									\
	  // try to zoom out																	\
	  ////////////////////////////////////////////////////////////////////////////////////////////	*/							\
	  while (	mipmapShift[0] < FirstSubLevel_Log2Subdiv - 1												\
	    &&	0 == m_mipmapPresence[ mipmapShift[0] + 1 ][ (nTmp = MIPMAP_SHIFT((mipmapShift[0] + 1), pos[0], pos[1], pos[2])) ])					\
	  {																			\
	    mipmapShift_nIndex = nTmp;																\
	    mipmapShift[0]++;																	\
	  }																			\
	}																			\
	else 																			\
	{																			\
	  /*///////////////////////////////////////////////////////////////////////////////////////////								\
	  // current mipmap cuboid 'mipmapShift' is NOT empty													\
	  // try to zoom in until we cannot zoom anymore, or we find an empty box										\
	  ////////////////////////////////////////////////////////////////////////////////////////////		*/						\
	  while (																		\
			mipmapShift[0] > 1 															\
		    && 	solidAngleRadius < Sub____EdgeSize * (1 << (mipmapShift[0]))												\
		    &&	0 != m_mipmapPresence[ mipmapShift[0] ][ mipmapShift_nIndex ]										\
	  )																			\
	  {																			\
	    mipmapShift[0]--;																	\
	    mipmapShift_nIndex = MIPMAP_SHIFT(mipmapShift[0], pos[0], pos[1], pos[2]);	      									\
	  }																			\
																				\
	  if ( 0 != m_mipmapPresence[ mipmapShift[0] ][ mipmapShift_nIndex ] && solidAngleRadius >= Sub____EdgeSize * (1 << mipmapShift[0]) )			\
	  {			/* the condition of the solid angle radius is met	*/									\
	    llNSAR++;																		\
	    renderingData.color = m_mipmapColor[ mipmapShift[0] ][ mipmapShift_nIndex ].m_color;								\
	    renderingData.currentFoundZ = currentSearchZ;													\
	    return true;																	\
	  }																			\
																				\
	}																			\
      } /* if ( mipmapShift > 0), else we will be testing atomic children until we get out the last partially filled box, which is of mipmap size 1 */		\
      STOP_CLOCK(level, 4);




#define POST_ZOOM_IN_OUT_MIPMAP_____SKIP_OR_TEST(	MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY	,	label_test_these_coords, Function		)		\
      /*//////////////////////////////////////////////////////////////////////////////////////////////////////////							\
      //																				\
      // if (mipmapShift[0] == 0)																	\
      // {																				\
      //	we need to test atomic children																\
      //	until Z is higher than the previous partially filled mipmapShift box (mipmapShift > 0)									\
      // }																				\
      // else																				\
      // {																				\
      //	if (we need to skip)																	\
      //	  OK;																			\
      //	else																			\
      //	{																			\
      //	  the mipmapShift is certainly 1															\
      //	  keep track of the current Max Z															\
      //	  set mipmapShift = 0																	\
      //	  switch to testing atomic																\
      //	}																			\
      // }																				\
      //																				\
      //////////////////////////////////////////////////////////////////////////////////////////////////////////	*/						\
																					\
      /* // did we find an empty mimmap box ????		*/													\
      if (																				\
		( mipmapShift[0] > 1 											)						\
	||	( mipmapShift[0] == 1	&&	0 == m_mipmapPresence[ mipmapShift[0] ][ mipmapShift_nIndex ]		)						\
	||	( mipmapShift[0] == 0	&&	( MIPMAP_0_DIRECT_ELEMENT_CHECK_EMPTY )					)						\
      )																					\
      {																					\
	/* LOG_POINTS_AND_Z(S) */;																		\
																					\
	if (mipmapShift[0] > 0)																		\
	{																				\
	  /* skip this box	*/																	\
	  currentSearchZ = mipmapShift_fPreviousMaxZ = currentBox_maxZ;													\
	  mipmapShift_fPreviousMinZ = currentBox_minZ;															\
	}																				\
	else	/* just move forward to the next atomic child	*/													\
	  currentSearchZ = currentBox_maxZ;																\
      }																					\
      else																				\
      {																					\
	if (mipmapShift[0] > 0)																		\
	{																				\
	  /* we failed to find an empty box																\
	  // do not skip anything, test these coords right now														\
	  // And keep track of the current box (which is of mipmapShift==1) as not empty, and proceed to mipmap tests only when we get out of this box	*/		\
																					\
	  /* keep track of the limits of this partially filled box			*/										\
	  mipmapShift_fPreviousMaxZ = currentBox_maxZ;															\
	  mipmapShift_fPreviousMinZ = currentBox_minZ;															\
	  mipmapShift_PreviousColor = m_mipmapColor[ mipmapShift[0] ][ mipmapShift_nIndex ].m_color.u32;								\
	  /* switch to atomic search							*/										\
	  mipmapShift[0] = 0;																		\
	  mipmapShift_nIndex = MIPMAP_SHIFT(mipmapShift[0], pos[0], pos[1], pos[2]);											\
	  /* and go back to calculate the atomic min & max Z				*/										\
	  goto label_test_these_coords;																	\
	}																				\
	else																				\
	{																				\
	  /* just test these coords	*/																\
	  																				\
	  if (currentBox_maxZ <= currentSearchZ) 															\
	    goto end__;																			\
																					\
	  renderingData.currentSearchZ = currentSearchZ;														\
	  renderingData.currentMaxZ  = currentBox_maxZ;														\
																					\
	  /* LOG_POINTS_AND_Z(F) */;																		\
																					\
																					\
	  /**/																				\
	  CHECK_CONTAINED_CHILD(pos[0], pos[1] << this->m_FirstSubLevel_Log2Subdiv, pos[2] << this->m_FirstSubLevel_Log2Subdiv_2, Function);				\
	  /**/																				\
																					\
	  currentSearchZ = currentBox_maxZ;	      															\
	}																				\
      }






/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



#define RAYTRACE_DECLARE_VARIABLES____1()																								\
    /*/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////	*/												\
    /*/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////	*/												\
    /*																	*/												\
    /* Coordinates (camera and mine) MUST be in the frame of the world									*/												\
    /* Here the coordinates can be outside of my coordinate system, need to adjust							*/												\
    /*																	*/												\
    /* my element have coordinates : [X, Y, Z ...] in [0 .. 2^Log2Subdiv * EdgeSize -1 ]						*/												\
    /*																	*/												\
    /*/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////	*/												\
    /*/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////	*/												\
																													\
    static int maxCoords[4] __attribute__ ((aligned (16))) = { this->m_FirstSubLevel_ElementCount - 1, this->m_FirstSubLevel_ElementCount - 1, this->m_FirstSubLevel_ElementCount - 1, this->m_FirstSubLevel_ElementCount - 1 }; 	\
																													\
    /*////////////////////////////////////////////////											*/												\
    /* first of all: if we dont have any content, then well, nothing									*/												\
    /*////////////////////////////////////////////////											*/												\
																													\
    if (this->m_color.m_density == 0)	/* this actually reflects how much our volume is filled */																	\
      return false;																											\
																													\
    float minZ 			__attribute__ ((aligned (16))) = renderingData.currentSearchZ;																		\
    float maxZ 			__attribute__ ((aligned (16))) = min(renderingData.currentFoundZ, renderingData.currentMaxZ);																		\
    float Sub____EdgeSize 	__attribute__ ((aligned (16))) = ____EdgeSize / this->m_FirstSubLevel_ElementCount;															\
    float deltaP[4]		__attribute__ ((aligned (16))) ;																					\
    float P0[4]			__attribute__ ((aligned (16))) ;



#define RAYTRACE_DECLARE_VARIABLES____2()																								\
    /*///////////////////////////////////////////////////								*/														\
    /* ok, now we know that the lineOfSight intersects our cuboid for Z values between minZ and maxZ			*/														\
    /*///////////////////////////////////////////////////								*/														\
																													\
    /*///////////////////////////////////////////////////								*/														\
    /* let's check the solidAngleRadius at our center									*/														\
    /* if that radius is at the same magnitude order or bigger than my size, 						*/														\
    /*		then there is no need to go further, just return my color as the color that we search for		*/														\
    /*//////////////////////////////////////////////////								*/														\
																													\
    register TFloat solidAngleRadius = (renderingData.fSolidAngleRadiusFactor) * ( renderingData.cameraRay->solidAngleRadiusB + (minZ) * renderingData.cameraRay->solidAngleRadiusA );    						\
    if (solidAngleRadius >= ____EdgeSize)																								\
    {																													\
      /*llNSAR++;*/																												\
      renderingData.color = this->m_color.m_color;																							\
      renderingData.currentFoundZ = minZ;																								\
      return true;																											\
    }																													\
																													\
    /*///////////////////////////////////////////////////								*/														\
    /*// let us walk through [minZ ... maxZ] along the lineOfSight and check all children that correspond to it		*/														\
    /*///////////////////////////////////////////////////								*/														\
																													\
																													\
																													\
    register TFloat currentSearchZ = minZ;																								\
    register int mipmapShift_nIndex = 0;																								\
    int mipmapShift[4] 			__attribute__ ((aligned (16))) = { FirstSubLevel_Log2Subdiv - 1, 0, 0, 0 };															\
    float mipmapShift_fPreviousMaxZ 	__attribute__ ((aligned (16))) = currentSearchZ;	/* this is the absolute END edge of the currently processed mipmap box  */								\
    float mipmapShift_fPreviousMinZ 	__attribute__ ((aligned (16))) ;			/* this is the absolute END edge of the currently processed mipmap box  */								\
    unsigned int mipmapShift_PreviousColor;							/* for the last tested mipmap 1 box					*/								\
    float currentBox_maxZ 		__attribute__ ((aligned (16))) ;																				\
    float currentBox_minZ 		__attribute__ ((aligned (16))) ;																				\
    int pos[4] 				__attribute__ ((aligned (16)));																					\
																													\
    register int NNNN = 0;																										\
    register int nTmp, nTmp2;
    
    
    
    
    


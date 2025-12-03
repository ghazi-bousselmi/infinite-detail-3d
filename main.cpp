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

#include <stdlib.h>
#include <stdio.h>
#include <memory.h>
#include <sys/time.h>
#include <unistd.h>
#include <time.h>

#include <sys/time.h>
#include <sys/resource.h>

#include <vector>

#include "camera/cameraA.h"
#include "camera/cameraB.h"
#include "camera/cameraC.h"

#include "bitmap/bitmap.h"
#include "sync/mutex.h"
#include "sync/semaphore.h"

//#include "geometry/cuboidcontainer_dyn_intermediary.h"
#include "geometry/cuboidcontainer_fixed_intermediary.h"
#include "geometry/cuboidcontainer_fixed_final.h"
#include "geometry/cuboidcontainer_fixed_bridge.h"


#define MEMORY_MAX 5*1024*1024

CDurationAccu<double, std::ratio<1> > durations[6][8];


long long int llNSAR = 0;




void ____exit(const char * msg, int exitcode = -1)
{
  printf("%s\n", msg);
  exit(exitcode);
}



typename cml::vector<int, cml::fixed<3> > cameraCoords( { 0, 0, 0} );




typedef float BaseType; 
typedef float TFloat; 
typedef float LosType;
const bool bNormalizeLOS = true;
typedef unsigned int TRGB;


const int Log2_Object = 2;

typedef CPlainTypeHolder<CColorRGBA> TVeryFinalType_Object;
typedef CPlainTypeHolder<CColorRGBA> TCollectionTypeHolder_Object;
typedef CCuboidVolumeContainer_Fixed_Final_Plain	<BaseType, TFloat, 3, 4,   TVeryFinalType_Object, TCollectionTypeHolder_Object,		CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_0_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_0_Object>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_1_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_1_Object>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_2_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_2_Object>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_3_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_3_Object>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_4_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_4_Object>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_5_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_5_Object>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_6_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_6_Object>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_7_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_7_Object>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_8_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_8_Object>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_9_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_9_Object>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_10_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_10_Object>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_11_Object;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 4,   CPtrTypeHolder<CCuboidVolumeContainer_Fixed_0_Object>,	CColorRGBA, unsigned int>  CObject;
//typedef CCuboidVolumeContainer_Fixed_0_Object	CObject;
	

const int object_edgeSizeOverall 		= (1 << 4) * (1<<4) * 1;
const int object_FirstSubLevel_EdgeSize     	= 	     (1<<4) * 1;
const float granularity	= 1;
	
template<
    typename TSize, 		
    typename TFloat,
    int N, 					// space dimension, MUST BE 3 for now
    typename TColor,
    typename TCameraElement, 
    typename TCameraLOSElement, 
    bool bCamerabNormalizeLOS,    
    class CObject
    >
class CObject_Wrapper:
      public CCuboidVolumeContainer_Fixed_Bridge_Wrapper<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>
{
public:
  explicit CObject_Wrapper(const cml::vector<int, cml::fixed<N> >&    myWorldCoordinates,
			   TSize 	EdgeSize,
			   CObject* 	pObject)
  {
    this->m_myWorldCoordinates = myWorldCoordinates;
    this->m_EdgeSize = EdgeSize;
    this->m_pObject = pObject;
  }

  virtual bool RayTrace(STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level)
  {
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    //
    // Here would be the place to do any corrdinates transformation on the object (scale, rotation, translation ...)
    // That is, these transformations should be done on the cameraRay (reciprocal transforms)
    //
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    return m_pObject->RayTrace(renderingData, renderingData.cameraPoint - this->m_myWorldCoordinates, this->m_EdgeSize, UID, level);
  }
  virtual bool RayTrace____111   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level)
  {
    /**
    if (	(*renderingData.curPresence)[level].size() > 0
      &&	(*renderingData.curPresence)[level].find(UID) != (*renderingData.curPresence)[level].end()	
      )
    {
      //if (renderingData.cameraRay->spacePoint[1] == 200)
      //  printf("%i %i Skipped\n", (int)renderingData.cameraRay->spacePoint[0], (int)renderingData.cameraRay->spacePoint[1]);
      return false;
    }
    renderingData.currentFoundZ = 1e+20;
    bool b = m_pObject->RayTrace____111(renderingData, renderingData.cameraPoint - this->m_myWorldCoordinates, this->m_EdgeSize, UID, level);
    (*renderingData.curPresence)[level].insert( UID );
    return b;
    */
    //renderingData.currentFoundZ = 1e+20;
    return m_pObject->RayTrace____111(renderingData, renderingData.cameraPoint - this->m_myWorldCoordinates, this->m_EdgeSize, UID, level);
  }
  virtual bool RayTrace____110   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level)
  {
    return m_pObject->RayTrace____110(renderingData, renderingData.cameraPoint - this->m_myWorldCoordinates, this->m_EdgeSize, UID, level);
  }
  virtual bool RayTrace____101   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level)
  {
    return m_pObject->RayTrace____101(renderingData, renderingData.cameraPoint - this->m_myWorldCoordinates, this->m_EdgeSize, UID, level);
  }
  virtual bool RayTrace____100   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level)
  {
    return m_pObject->RayTrace____100(renderingData, renderingData.cameraPoint - this->m_myWorldCoordinates, this->m_EdgeSize, UID, level);
  }
  virtual bool RayTrace____011   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level)
  {
    return m_pObject->RayTrace____011(renderingData, renderingData.cameraPoint - this->m_myWorldCoordinates, this->m_EdgeSize, UID, level);
  }
  virtual bool RayTrace____010   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level)
  {
    return m_pObject->RayTrace____010(renderingData, renderingData.cameraPoint - this->m_myWorldCoordinates, this->m_EdgeSize, UID, level);
  }
  virtual bool RayTrace____001   (STRenderingData<TSize, TFloat, N, TColor, TCameraElement, TCameraLOSElement, bCamerabNormalizeLOS>& renderingData, register ULLI UID, register unsigned int level)
  {
    return m_pObject->RayTrace____001(renderingData, renderingData.cameraPoint - this->m_myWorldCoordinates, this->m_EdgeSize, UID, level);
  }
  
  virtual TColor GetColor()
  {
    return this->m_pObject->GetColor();
  }
  
  CObject*				m_pObject;
};


const int Log2_World = 3;

typedef CPtrTypeHolder<CCuboidVolumeContainer_Fixed_Bridge_Wrapper<BaseType, TFloat, 3, CColorRGBA, BaseType, LosType, bNormalizeLOS> > TVeryFinalType;
typedef CPtrTypeHolder< std::vector<CCuboidVolumeContainer_Fixed_Bridge_Wrapper<BaseType, TFloat, 3, CColorRGBA, BaseType, LosType, bNormalizeLOS>* > > TCollectionTypeHolder;

typedef CCuboidVolumeContainer_Fixed_Bridge_Ptr_Ptr	<BaseType, TFloat, 3, 7,     TVeryFinalType, TCollectionTypeHolder,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_0;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 4,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_0>,		CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_1;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 4,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_1>,		CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_2;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 2,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_2>,		CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_3;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, Log2_World,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_3>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_4;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, Log2_World,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_4>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_5;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, Log2_World,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_5>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_6;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, Log2_World,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_6>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_7;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, Log2_World,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_7>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_8;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, Log2_World,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_8>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_9;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, Log2_World,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_9>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_10;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, Log2_World,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_10>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_11;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, Log2_World,     CPtrTypeHolder<CCuboidVolumeContainer_Fixed_11>,	CColorRGBA, unsigned int> CCuboidVolumeContainer_Fixed_12;
typedef CCuboidVolumeContainer_Fixed_Intermediary_Ptr	<BaseType, TFloat, 3, 8,              CPtrTypeHolder<CCuboidVolumeContainer_Fixed_0>,	CColorRGBA, unsigned int> 
    CWorld;

CWorld * world;
const int world_edgeSizeOverall 	= (1 << 8) * (1<<7) * (1<<7) /*object_edgeSizeOverall*/;
const int world_FirstSubLevel_EdgeSize	= 	     (1<<7) * (1<<7) /*object_edgeSizeOverall*/;






template<typename Element, typename TFloat, int N, typename LOSElement = Element, bool bNormalizeLOS = true>
class CMTRenderer
{
protected:
  void Resize(int nThreadsCount)
  {
    for (unsigned int i = nThreadsCount; i < m_pThreads.size(); i++)
    {
      if (m_pThreads[i])
	delete m_pThreads[i];
    }
    
    m_pThreads.resize(nThreadsCount);    
    
    for (unsigned int i = 0; i < m_pThreads.size(); i++)
    {
      if (!m_pThreads[i])
	m_pThreads[i] = new CRenderingThread(this);
    }
  }

public:
  
  typedef CAbstractCamera<Element, TFloat, N, LOSElement, bNormalizeLOS> TCamera;
  
  CMTRenderer(TCamera* pCamera, TRGB* bitmap)
  {
    m_pCamera = pCamera;
    m_bitmap  = bitmap;
  }
  virtual ~CMTRenderer()
  {
    Resize(0);
  }
  
  bool Init(int nThreadsCount)
  {
    if (nThreadsCount <= 0)
      return false;
        
    Resize(nThreadsCount);
    
    for (unsigned int i = 0; i < m_pThreads.size(); i++)
    {
      if (!m_pThreads[i]->StartThread())
	return false;
      m_pThreads[i]->SetAffinity(i);
    }
    return true;
  }
  void Uninit()
  {
    Resize(0);
  }
  
  bool Render(TCamera* pCamera, TRGB* bitmap)
  {
    m_pCamera = pCamera;
    m_bitmap  = bitmap;
    m_nNextAvailableYScanlineToRender = 0;
    memset(bitmap, 0, sizeof(TRGB) * pCamera->GetResolution()[0] * pCamera->GetResolution()[1]);
    
    if (m_pThreads.size() == 0)
    {
      CRenderingThread t(this);
      int resy = pCamera->GetResolution()[1];
      t.PreRendering();
      for (int y = 0; y < resy; y++)
	t.PerformRendering(y);
    }
    else
    {
      for (unsigned int i = 0; i < m_pThreads.size(); i++)
      {
	if (!m_pThreads[i]->LaunchAction(0))
	{
	  // wait for all threads to finish their action
	  for (unsigned int j = 0; j < i; j++)
	    m_semaphoreThreadEndedWorking.Wait();
	  return false;
	}
      }
      // wait for all threads to finish their action
      for (unsigned int i = 0; i < m_pThreads.size(); i++)
	m_semaphoreThreadEndedWorking.Wait();
    }
    return true;
  }
  
  
  class CRenderingThread
  {
    friend class CMTRenderer;
  public:
    typedef CAbstractCamera<Element, TFloat, N, LOSElement, bNormalizeLOS> TCamera;
      
    CRenderingThread(CMTRenderer* pParent)
    {
      m_nAction = 0;
      m_pParent = pParent;
    }
    ~CRenderingThread()
    {
      StopThread();
    }
    void StopThread()
    {
      m_threadMutex.Lock();
      if (m_apThread.get())
      {
	m_threadWorkingMutex.Lock();
	m_performActionSemaphore.Up();
	m_nAction = -1;
	m_threadWorkingMutex.UnLock();
	
	
	pthread_join(*m_apThread.get(), NULL);
	m_apThread.reset(0);
      }
      m_threadMutex.UnLock();
    }
    bool StartThread()
    {
      bool bResult = true;
      m_threadMutex.Lock();
      if (m_apThread.get())
      {
	m_threadWorkingMutex.Lock();
	m_performActionSemaphore = CSemaphore();
	m_nAction = 0;
	m_threadWorkingMutex.UnLock();
      }
      else
      {
	m_nAction = 0;
	m_apThread.reset(new pthread_t);
	m_performActionSemaphore = CSemaphore();
	if(pthread_create(m_apThread.get(), NULL, &Run_Static, this))
	{
	  m_apThread.reset(0);
	  bResult = false;
	}
      }
      m_threadMutex.UnLock();
      return bResult;
    }
    bool LaunchAction(int nAction, bool bStartThreadIfStopped = true)
    {
      if (	!m_apThread.get()
	&&	(!bStartThreadIfStopped || !StartThread()) )
	return false;

      m_threadWorkingMutex.Lock();
      m_nAction = nAction;
      m_performActionSemaphore.Up();
      m_threadWorkingMutex.UnLock();
      return true;
    }
    void SetAffinity( int nProcesssorIndex )
    {
      nProcesssorIndex = nProcesssorIndex % GetCpuCount();
      if (! m_apThread.get() )
	return;
      cpu_set_t cpuset;
      CPU_ZERO(&cpuset);
      CPU_SET(nProcesssorIndex, &cpuset);

      int i;
      if (0 != (i = pthread_setaffinity_np(*m_apThread.get(), sizeof(cpu_set_t), &cpuset)))
      {
	printf("ERROR: pthread_setaffinity_np = %i\n", i);
	exit(-1);
      }
    }
    
  public:
    
  protected:
    static void* Run_Static(void *arg)
    {
      return ((CRenderingThread*)arg)->Run();
    }
    void* Run()
    {
      while(1)
      {
	m_performActionSemaphore.Wait();
	m_threadWorkingMutex.Lock();
	if (m_nAction < 0)
	{
	  m_threadWorkingMutex.Unlock();
	  break;
	}
	if (m_nAction >= 0)
	{
	  // draw
	  PreRendering();
	  
	  register unsigned int y;
	  
	  while(1)
	  {
	    /*
	    m_pParent->m_mutexNextAvailableYScanlineToRender.Lock();	    
	    y = m_pParent->m_nNextAvailableYScanlineToRender;
	    m_pParent->m_nNextAvailableYScanlineToRender += 16;	    
	    m_pParent->m_mutexNextAvailableYScanlineToRender.UnLock();
	    */
	    
	    y = __sync_fetch_and_add(&m_pParent->m_nNextAvailableYScanlineToRender, 16);
	    
	    /**/
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    if (y >= m_resY) break; PerformRendering(y); y++;
	    /**/
	    
	  }
	}
	m_pParent->m_semaphoreThreadEndedWorking.Up();
	m_threadWorkingMutex.Unlock();
      }
      return 0;
    }
    void __attribute__((__always_inline__)) PreRendering()
    {
      m_resX = m_pParent->m_pCamera->GetResolution()[0];
      m_resY = m_pParent->m_pCamera->GetResolution()[1];
      m_pCamera = m_pParent->m_pCamera;
      m_bitmap = m_pParent->m_bitmap;
    }
    inline __attribute__((__always_inline__)) void PerformRendering(register unsigned int Y)
    {
      Y = Y * m_resX;
      register TRGB* bitmap = m_bitmap + Y; 
      PerformRendering(Y, bitmap);
    }
    inline __attribute__((__always_inline__)) void PerformRendering(register unsigned int offs, register TRGB* bitmap, bool bVerbose = false)
    {
      register unsigned int offsMax = offs + m_resX;
      
      register typename TCamera::STSpaceSurfacePoint*
	ssp = &m_pCamera->m_arrayCameraPoints[offs];

      STRenderingData<BaseType, TFloat, N, CColorRGBA, BaseType, LosType, bNormalizeLOS> renderingData;
      
      for ( ; offs < offsMax; offs++, bitmap++, ssp++ )
      {
	renderingData.cameraRay = ssp;
	renderingData.currentSearchZ = 0;
	renderingData.currentFoundZ  = 1e+30;
	renderingData.currentMaxZ    = 1e+30;
	renderingData.fSolidAngleRadiusFactor = 1.0f;
	renderingData.bVerbose = bVerbose;
	renderingData.cameraPoint = cameraCoords + ssp->spacePoint;

	if (world->RayTrace<BaseType, LosType, bNormalizeLOS>(renderingData, renderingData.cameraPoint, world_edgeSizeOverall, 1, 0))
	  *bitmap = renderingData.color.u32;
      }
    }
    
    static inline __attribute__((__always_inline__)) int GetCpuCount()
    {
      cpu_set_t cs;
      CPU_ZERO(&cs);
      sched_getaffinity(0, sizeof(cs), &cs);

      int count = 0;
      for (int i = 0; i < 64; i++)
      {
	if (CPU_ISSET(i, &cs))
	count++;
      }
      return count;
    }

  protected:
    ////////////////////////////////////////////////////
    CMutex			m_threadMutex;
    std::auto_ptr<pthread_t>	m_apThread;

    ////////////////////////////////////////////////////
    // control sequences
    CMutex		m_threadWorkingMutex;
    CMTRenderer*	m_pParent;
    CSemaphore 		m_performActionSemaphore;
    int			m_nAction;	// >= 0 ==> reder a scanline; < 0 exit thread
    
    // local storage
    unsigned int m_resX;
    unsigned int m_resY;
    TCamera *m_pCamera;
    TRGB* m_bitmap;
  };
  
  
protected:
  friend class CRenderingThread;
  TCamera* 	m_pCamera;
  TRGB* 			m_bitmap;
  std::vector< CRenderingThread* >	m_pThreads;
  CSemaphore m_semaphoreThreadEndedWorking;

  int m_nNextAvailableYScanlineToRender;
  CMutex m_mutexNextAvailableYScanlineToRender;
};


inline void CreateCube(CObject* basicObject, const cml::vector<int, cml::fixed<3> >& center, float Radius0,
  const CColorRGBA& c1, const CColorRGBA& c2, const CColorRGBA& c3, const CColorRGBA& c4, const CColorRGBA& c5, const CColorRGBA& c6 , int nInterlace
)
{
  typename CWorld::TIntCoordinates coords;
  int nc = 0;
  for (float y = -Radius0; y <= Radius0; y += nInterlace )
  {

    for (float x = -Radius0; x <= Radius0; x += nInterlace , nc += 6)
    {
      coords[0] = center[0] + x;
      coords[1] = center[1] + y;
      coords[2] = center[2] - Radius0;
      basicObject->AddFinalItem<CColorRGBA>(c1, coords, object_FirstSubLevel_EdgeSize);

      coords[0] = center[0] + x;
      coords[1] = center[1] + y;
      coords[2] = center[2] + Radius0;
      basicObject->AddFinalItem<CColorRGBA>(c2, coords, object_FirstSubLevel_EdgeSize);

      coords[0] = center[0] + x;
      coords[1] = center[1] - Radius0;
      coords[2] = center[2] + y;
      basicObject->AddFinalItem<CColorRGBA>(c3, coords, object_FirstSubLevel_EdgeSize);

      coords[0] = center[0] + x;
      coords[1] = center[1] + Radius0;
      coords[2] = center[2] + y;
      basicObject->AddFinalItem<CColorRGBA>(c4, coords, object_FirstSubLevel_EdgeSize);

      
      coords[0] = center[0] - Radius0;
      coords[1] = center[1] + x;
      coords[2] = center[2] + y;
      basicObject->AddFinalItem<CColorRGBA>(c5, coords, object_FirstSubLevel_EdgeSize);

      coords[0] = center[0] + Radius0;
      coords[1] = center[1] + x;
      coords[2] = center[2] + y;
      basicObject->AddFinalItem<CColorRGBA>(c6, coords, object_FirstSubLevel_EdgeSize);
    }   
    
    struct rusage _ru;
    getrusage(RUSAGE_SELF, &_ru);
    
    if ( _ru.ru_maxrss >= MEMORY_MAX )
    {
      printf("Current memory usage = %i MB, max is %i MB, stopping\n",  _ru.ru_maxrss, MEMORY_MAX);
      break;
    }
  }
  
  printf("Cube : points = %i, granularity=%f, Radius=%f\n", nc, granularity);  
}

inline void CreateCircle(CObject* basicObject, const cml::vector<int, cml::fixed<3> >& center, 
			 float RadiusX, float RadiusY,
			 const CWorld::TCoordinates& baseX,
			 const CWorld::TCoordinates& baseY,
			 const CColorRGBA& c1,
			 const CColorRGBA& c2,
			 int nInterlace,
			 int * pnc = 0,
			 bool bVerbose = false
			)
{
  typename CWorld::TIntCoordinates coords;
  int nc = 0;
  float R = max(RadiusX, RadiusY);
  float dA = R > granularity ? granularity / R : 3.1415 / 5;
  CColorRGBA rgba;
  for (float a = 0; a <= (2*3.1416); a += dA, nc++)
  {
    float s = sin(a);
    float c = cos(a);
    coords = center + (RadiusX * c) * baseX + (RadiusY * s) * baseY;
    
    rgba.SetWeighted(c1, s*s,      c2, c*c);
    
    basicObject->AddFinalItem<CColorRGBA>(rgba, coords, object_FirstSubLevel_EdgeSize);
  }   

  if (bVerbose)
    printf("circle points = %i, granularity=%f\n", nc, granularity);
  if (pnc)
    *pnc = nc;
}


inline void CreateSphere(CObject* basicObject, const cml::vector<int, cml::fixed<3> >& center, float Radius0, const CColorRGBA& c1, const CColorRGBA& c2, int nInterlace)
{
  typename CWorld::TIntCoordinates coords;
  int nc = 0;
  
  float Radius2 = Radius0 * Radius0;
  float in2 = nInterlace * nInterlace;
  float stmp, ctmp, s, c;
  CColorRGBA rgba;

  for (float a1 = 0; a1 <= 3.1416; )
  {
    c  = cos(a1);
    s  = sin(a1);
    float z  = Radius0 * c;
    float R2 = Radius0 * s;
    float dA = R2 > granularity ? granularity / R2 : 3.1415 / 5;
    
    for (float a = 0; a <= (2*3.1416); a += dA, nc++)
    {
      float s__ = sin(a);
      float c__ = cos(a);
      coords[0] = center[0] + R2 * c__;
      coords[1] = center[1] + R2 * s__;
      coords[2] = center[2] + z;
      
      rgba.SetWeighted(c1, s__ * s__,		c2, c__ * c__);
      
      basicObject->AddFinalItem<CColorRGBA>(rgba, coords, object_FirstSubLevel_EdgeSize);
    }   
    
    // now move the angle a1
    float dA1 = 3.1416 / 5;
    do
      dA1 *= 0.9;
    while(Radius2 * (c - (ctmp=cos(a1+dA1)) )*(c - ctmp) + (s - (stmp=sin(a1+dA1)) ) *(s - stmp) > in2);
    a1 += dA1;
  }
  
  printf("Sphere points = %i, granularity=%f\n", nc, granularity);
}

inline void CreateSphere(CObject* basicObject, const cml::vector<int, cml::fixed<3> >& center, 
			 float RadiusX, float RadiusY, float RadiusZ, 
			 const CWorld::TCoordinates& baseX,
			 const CWorld::TCoordinates& baseY,
			 const CWorld::TCoordinates& baseZ,
			 const CColorRGBA& c1,
			 const CColorRGBA& c2,
			 const CColorRGBA& c3,
			 int nInterlace)
{
  typename CWorld::TIntCoordinates coords;
  int nc = 0, nnnn;  
  
  if (RadiusZ >= RadiusX && RadiusZ >= RadiusY && RadiusX >= RadiusY)
  {
    float Rx2 = RadiusX * RadiusX;
    float Rz2 = RadiusZ * RadiusZ;
    float in2 = nInterlace * nInterlace;
    float stmp, ctmp, s, c;
    
    for (float a1 = 0; a1 <= 3.1416; )
    {
      c = cos(a1);
      s = sin(a1);

      CreateCircle(basicObject, center + c * RadiusZ * baseZ, s * RadiusX, s * RadiusY, baseX, baseY, c1, c2, nInterlace, &nnnn);
      nc += nnnn;
      
      // now move the angle a1
      float dA1 = 3.1416 / 5;
      do
	dA1 *= 0.9;
      while( Rz2 * (c - (ctmp=cos(a1+dA1)) )*(c - ctmp) + Rx2 * (s - (stmp=sin(a1+dA1)) ) * (s - stmp) > in2);
      a1 += dA1;
    }
  }
  else if (RadiusY >= RadiusX && RadiusY >= RadiusZ)
  {
    if (RadiusX >= RadiusZ)
      CreateSphere(basicObject, center, RadiusX, RadiusZ, RadiusY, baseX, baseZ, baseY, c1, c3, c2, nInterlace);
    else
      CreateSphere(basicObject, center, RadiusZ, RadiusX, RadiusY, baseZ, baseX, baseY, c3, c1, c2, nInterlace);
    return;
  }
  else // if (RadiusX is the max)
  {
    if (RadiusY >= RadiusZ)
      CreateSphere(basicObject, center, RadiusY, RadiusZ, RadiusX, baseY, baseZ, baseX, c2, c3, c1, nInterlace);
    else
      CreateSphere(basicObject, center, RadiusZ, RadiusY, RadiusX, baseZ, baseY, baseX, c3, c2, c1, nInterlace);
    return;
  }  
  
  printf("Sphere points = %i, granularity=%f\n", nc, granularity);
}



inline void CreateTaurus(CObject* basicObject, const cml::vector<int, cml::fixed<3> >& center, 
			 float RadiusX, float RadiusY, float RadiusZ,
			 const CWorld::TCoordinates& baseX,
			 const CWorld::TCoordinates& baseY,
			 const CColorRGBA& c1,
			 const CColorRGBA& c2,
			 int nInterlace)
{
  typename CWorld::TIntCoordinates coords;
  int nc = 0;
  float R = min(RadiusX, RadiusY);
  float dA = R > granularity ? granularity / R : 3.1415 / 5;
  //CWorld::TCoordinates baseZ = baseX ^ baseY;
  CWorld::TCoordinates baseZ;
  // cross product
  baseZ[0] = baseX[1] * baseY[2] - baseX[2] * baseY[1];
  baseZ[1] = baseX[2] * baseY[0] - baseX[0] * baseY[2];
  baseZ[2] = baseX[0] * baseY[1] - baseX[1] * baseY[0];
  
  baseZ.normalize();
  
  for (float a = 0; a <= (2*3.1416); a += dA, nc++)
  {
    float s = sin(a);
    float c = cos(a);
    CWorld::TCoordinates tmp = (RadiusX * c) * baseX + (RadiusY * s) * baseY;    
    coords = center + tmp;
    
    tmp.normalize();
    
    int nnnn;
    CreateCircle(basicObject, coords, RadiusZ, RadiusZ, tmp, baseZ, c1, c2, nInterlace, &nnnn, false);
    nc += nnnn;
  }   

  printf("taurus points = %i, granularity=%f\n", nc, granularity);
}

inline void CreateLine(CObject* basicObject, const cml::vector<int, cml::fixed<3> >& center, 
				  float Radius,
				  const CWorld::TCoordinates& vector,
				  const CColorRGBA& c1,
				  const CColorRGBA& c2,
				  int nInterlace,
				  int * pnc = 0,
				  bool bVerbose = false
 				)
{
  typename CWorld::TIntCoordinates coords;
  int nc = 0;
  CColorRGBA rgba;
  
  for (float x = -Radius; x <= Radius ; x += nInterlace, nc++)
  {
    coords = center + x * vector;
    float xx = (x + Radius) / Radius / 2;
    rgba.SetWeighted(
      c1,	xx * xx	,
      c2,	1.0 - xx * xx
    );
    
    basicObject->AddFinalItem<CColorRGBA>(rgba, coords, object_FirstSubLevel_EdgeSize);    
  }
  if (bVerbose)
    printf("line points = %i, granularity=%f\n", nc, granularity);
  if (pnc)
    *pnc = nc;
}

inline void CreateParallelogramme(CObject* basicObject, const cml::vector<int, cml::fixed<3> >& center, 
			 float RadiusX, float RadiusY,
			 const CWorld::TCoordinates& baseX,
			 const CWorld::TCoordinates& baseY,
			  const CColorRGBA& c1,
			  const CColorRGBA& c2,
			  bool bFilled,
			 int nInterlace,
			 int *pnc = 0,
			 bool bVerbose = false
 				)
{
  typename CWorld::TIntCoordinates coords;
  int nc = 0;  
  int nnnn;
  
  if (!bFilled)
  {  
    CreateLine(basicObject, center + RadiusX * baseX, RadiusY, baseY, c1, c2, nInterlace, &nnnn);	nc += nnnn;
    CreateLine(basicObject, center - RadiusX * baseX, RadiusY, baseY, c1, c2, nInterlace, &nnnn);	nc += nnnn;

    CreateLine(basicObject, center + RadiusY * baseY, RadiusX, baseX, c2, c1, nInterlace, &nnnn);	nc += nnnn;
    CreateLine(basicObject, center - RadiusY * baseY, RadiusX, baseX, c2, c1, nInterlace, &nnnn);	nc += nnnn;
  }
  else
  {
    if (RadiusX < RadiusY)
    {
      for (float x = -RadiusX ; x <= RadiusX; x += nInterlace)
      {
	CreateLine(basicObject, center + x * baseX, RadiusY, baseY, c1, c2, nInterlace, &nnnn, false);	
	nc += nnnn;
      }
    }
    else
    {
      for (float y = -RadiusY ; y <= RadiusY; y += nInterlace)
      {
	CreateLine(basicObject, center + y * baseY, RadiusX, baseX, c2, c1, nInterlace, &nnnn, false);	
	nc += nnnn;
      }
    }    
  }
  
  if (bVerbose)
    printf("parallelogramme%s points = %i, granularity=%f\n", bFilled ? "-filled" : "", nc, granularity);
  if (pnc)
    *pnc = nc;
}

inline void CreateParallipipede(CObject* basicObject, const cml::vector<int, cml::fixed<3> >& center, 
			 float RadiusX, float RadiusY, float RadiusZ,
			 const CWorld::TCoordinates& baseX,
			 const CWorld::TCoordinates& baseY,
			 const CWorld::TCoordinates& baseZ,
			  const CColorRGBA& c1,
			  const CColorRGBA& c2,
			  const CColorRGBA& c3,
			  bool bFilled,
			 int nInterlace,
			 int *pnc = 0,
			 bool bVerbose = false
 				)
{
  typename CWorld::TIntCoordinates coords;
  int nc = 0;  
  int nnnn;
  
  CreateParallelogramme(basicObject, center - RadiusX * baseX, RadiusY, RadiusZ, baseY, baseZ, c2, c3, bFilled, nInterlace, &nnnn); nc += nnnn;
  CreateParallelogramme(basicObject, center + RadiusX * baseX, RadiusY, RadiusZ, baseY, baseZ, c2, c3, bFilled, nInterlace, &nnnn); nc += nnnn;
  
  CreateParallelogramme(basicObject, center - RadiusY * baseY, RadiusX, RadiusZ, baseX, baseZ, c1, c3, bFilled, nInterlace, &nnnn); nc += nnnn;
  CreateParallelogramme(basicObject, center + RadiusY * baseY, RadiusX, RadiusZ, baseX, baseZ, c1, c3, bFilled, nInterlace, &nnnn); nc += nnnn;

  CreateParallelogramme(basicObject, center - RadiusZ * baseZ, RadiusX, RadiusY, baseX, baseY, c1, c2, bFilled, nInterlace, &nnnn); nc += nnnn;
  CreateParallelogramme(basicObject, center + RadiusZ * baseZ, RadiusX, RadiusY, baseX, baseY, c1, c2, bFilled, nInterlace, &nnnn); nc += nnnn;
  
  if (bVerbose)
    printf("parallepipede%s points = %i, granularity=%f\n", bFilled ? "-filled" : "", nc, granularity);
  if (pnc)
    *pnc = nc;
}



int main(int argc, char ** argv)
{
  struct rusage _ru;    
  
  if (argc > 1 || !argv[0])
  {
    printf("No arguments accepted (for now). Exiting.\n");
    exit(-1);
  }
  
  const BaseType tcameraSizeFactor = 2;
  
  
  CAbstractCamera<BaseType, TFloat, 3, LosType, bNormalizeLOS>* camera;
  camera = new CCameraA<BaseType, TFloat, 3, LosType, bNormalizeLOS>();
    
  CAbstractCamera<BaseType, TFloat, 3, LosType, bNormalizeLOS>::TEdgeSizes sizes;
  CAbstractCamera<BaseType, TFloat, 3, LosType, bNormalizeLOS>::TResolution resolution;

  if (!camera->SetEyeOrdinate(-800* tcameraSizeFactor ))
    ____exit("error in cam.SetEyeOrdinate()"); 
  
  resolution[0] = 1200;
  resolution[1] = 600;
  sizes[0] = resolution[0] * tcameraSizeFactor;
  sizes[1] = resolution[1] * tcameraSizeFactor;
  if (!camera->SetEdgeSizes(sizes))
    ____exit("error in cam.SetEdgeSizes()");
  

  if (!camera->SetResolution(resolution))
    ____exit("error in cam.SetResolution()");
  
  /*
  for (int y = 0 ; y < resolution[1] ; y ++)
  {
    for (int x = 0 ; x < resolution[0] ; x++)
    {
      CCameraA<BaseType, TFloat, 3, LosType, bNormalizeLOS>::STSpaceSurfacePoint* ssp = &camera->m_arrayCameraPoints[y * resolution[0] + x];
      printf("(%3i,%3i)=(%1.6f, %1.6f)=(%1.6f, %1.6f, %1.6f)=(A=%1.6lf, B=%1.6lf)   ", x, y, ssp->spacePoint[0], ssp->spacePoint[1], 
	     ssp->lineOfSight[0], ssp->lineOfSight[1], ssp->lineOfSight[2], 0.0+ssp->solidAngleRadiusA, 0.0+ssp->solidAngleRadiusB);
      if (0 == (x % 2))
	printf("\n");
    }
  }
  */
  
  printf("Debug 2\n"); fflush(stdout);

  TRGB* bitmap = (TRGB*) malloc( sizeof(TRGB) * camera->GetResolution()[0] * camera->GetResolution()[1]);
  
  
  //int then, now;
  CDurationAccu<double> dur;
 
  world = new CWorld (world_edgeSizeOverall, world_FirstSubLevel_EdgeSize, cml::vector<int, cml::fixed<3> >( {0, 0, 0} ) );
  getrusage(RUSAGE_SELF, &_ru); printf("Current memory usage = %lf MB\n",  _ru.ru_maxrss / 1024.0);
  
  printf("CCuboidVolumeContainer_Dyn<int, 3, PCCuboidVolumeContainer_Fixed, CColorRGBA, unsigned int>() .count = %i = %i ^3, length %i, sublength %i\n", (int)( -1), (int)( world->m_FirstSubLevel_ElementCount ), (int)( world_edgeSizeOverall ), (int)( world_FirstSubLevel_EdgeSize ) );
  printf("Level 2: .count = %i = %i ^3, length %i, sublength %i\n", 
	(int)( CCuboidVolumeContainer_Fixed_0::m_FirstSubLevel_ElementCount_Overall ), (int)( CCuboidVolumeContainer_Fixed_0::m_FirstSubLevel_ElementCount ), 
	(int)( world_edgeSizeOverall / world->m_FirstSubLevel_ElementCount ), 
	(int)( world_edgeSizeOverall / world->m_FirstSubLevel_ElementCount / CCuboidVolumeContainer_Fixed_0::m_FirstSubLevel_ElementCount ) );
  /*printf("Level 1: .count = %i = %i ^3, length %i, sublength %i\n", 
	(int)( CCuboidVolumeContainer_Fixed_1::m_FirstSubLevel_ElementCount_Overall ), (int)( CCuboidVolumeContainer_Fixed_1::m_FirstSubLevel_ElementCount ), 
	(int)( world_edgeSizeOverall / world->m_FirstSubLevel_ElementCount ), 
	(int)( world_edgeSizeOverall / world->m_FirstSubLevel_ElementCount / CCuboidVolumeContainer_Fixed_1::m_FirstSubLevel_ElementCount ) );*/
  
  
  /**/
  {	int k; printf("paused, press a key"); scanf("%c", &k);  	}
  
  //then = time(0);
  dur.clear(); dur.start();

  float Radius0 = object_edgeSizeOverall / 2;

      
  typename cml::vector<int, cml::fixed<3> > center({ (int)(object_edgeSizeOverall / 2), (int)(object_edgeSizeOverall / 2), (int)(object_edgeSizeOverall / 2) });
  
  
  CColorRGBA rgba; 
  CColorRGBA rgba__;
  CColorRGBA rgba_green;
  CColorRGBA rgba_red;  
  CColorRGBA rgba_blue; 

  CColorRGBA rgba_rb;   
  CColorRGBA rgba_rg;   
  CColorRGBA rgba_bg;   

  rgba	    .u32 = 0xf0F0f000;
  rgba__    .u32 = 0xf0F0f000;
  rgba_green.u32 = 0xf000F000;
  rgba_red  .u32 = 0xf0F00000;
  rgba_blue .u32 = 0xf00000F0;

  rgba_rb  .u32	= 0xf0F000F0;
  rgba_rg  .u32	= 0xf0F0F000;
  rgba_bg  .u32	= 0xf000F0F0;

  printf("original color x0%08X, Radius0=%1.2f\n", rgba, Radius0);
  
  
  /**/
  CObject * cube = new CObject(object_edgeSizeOverall, object_FirstSubLevel_EdgeSize, cml::vector<int, cml::fixed<3> >( {0, 0, 0} ) );
  CObject * sphere = new CObject(object_edgeSizeOverall, object_FirstSubLevel_EdgeSize, cml::vector<int, cml::fixed<3> >( {0, 0, 0} ) );
  CObject * taurus = new CObject(object_edgeSizeOverall, object_FirstSubLevel_EdgeSize, cml::vector<int, cml::fixed<3> >( {0, 0, 0} ) );
  CObject * parallelipipede = new CObject(object_edgeSizeOverall, object_FirstSubLevel_EdgeSize, cml::vector<int, cml::fixed<3> >( {0, 0, 0} ) );
  CObject * sphere_2 = new CObject(object_edgeSizeOverall, object_FirstSubLevel_EdgeSize, cml::vector<int, cml::fixed<3> >( {0, 0, 0} ) );  
  printf("Just created empty objects : ");
  getrusage(RUSAGE_SELF, &_ru); printf("Current memory usage = %lf MB\n",  _ru.ru_maxrss / 1024.0);
  
  {
    CWorld::TCoordinates baseX({ 1.0f, 0.0f, 0.0f });
    CWorld::TCoordinates baseY_Bias({ 0.0f, sqrt(2.0)/2.0f, sqrt(2.0)/2.0f });
    CWorld::TCoordinates baseY({ 0.0f, 1.0f, 0.0f });
    CWorld::TCoordinates baseZ({ 0.0f, 0.0f, 1.0f});

    CreateParallipipede(parallelipipede, center, Radius0 * 0.5, Radius0 * 0.5, Radius0 * 0.5, baseX, baseY, baseZ, rgba_blue, rgba_green, rgba_red, true, granularity, 0, true);
    getrusage(RUSAGE_SELF, &_ru); printf("Current memory usage = %lf MB\n",  _ru.ru_maxrss / 1024.0);
    
    //CreateCircle(circle, center, Radius0 / 5, Radius0 / 5, baseX, baseY, granularity);
    
    //CreateSphere(sphere, center, Radius0, granularity);
    //CreateSphere(sphere, center, Radius0-granularity, granularity);
    CreateSphere(sphere, center, Radius0 * 0.5, Radius0 * 0.5, Radius0 * 0.5, baseX, baseY, baseZ, rgba_blue, rgba_green, rgba_green, granularity);
    getrusage(RUSAGE_SELF, &_ru); printf("Current memory usage = %lf MB\n",  _ru.ru_maxrss / 1024.0);
    
    CreateTaurus(taurus, center, Radius0 * 0.8, Radius0 * 0.8, Radius0 / 6, baseX, baseY, rgba_green, rgba_red, granularity);
    getrusage(RUSAGE_SELF, &_ru); printf("Current memory usage = %lf MB\n",  _ru.ru_maxrss / 1024.0);
    
    //CreateCube(cube, center, Radius0, granularity);
    CreateParallipipede(cube, center, Radius0*0.8, Radius0  * 0.5, Radius0  * 0.5, baseX, baseY_Bias, baseZ, rgba_red, rgba_green, rgba_blue, true, granularity, 0, true);
    getrusage(RUSAGE_SELF, &_ru); printf("Current memory usage = %lf MB\n",  _ru.ru_maxrss / 1024.0);
    
    CreateSphere(sphere_2, center, Radius0 * 0.33, Radius0 * 0.75, Radius0 * 0.1, baseX, baseY_Bias, baseZ, rgba_blue, rgba_blue, rgba_red, granularity);
    getrusage(RUSAGE_SELF, &_ru); printf("Current memory usage = %lf MB\n",  _ru.ru_maxrss / 1024.0);
  }
  /**/
  
  
  //now = time(0);
  //printf("DT = %lf\n", (now / 1.0) - (then / 1.0));
  dur.stop();
  printf("DT = %lf\n", dur.get().count());

  //then = time(0);
  dur.clear(); dur.start();
  int nO = 0;
  int x=0, y=0, z=0;
  for (z = -10; z <= 10; z++)
  {
    printf("z=%i, ", z);
    for (y = -10; y <= 10; y++)
    {
      for (x = -10; x <= 10; x++, nO++)
      {
	const double dObjCoordsFactor = 4;
	cml::vector<int, cml::fixed<3> > C;
	C[0] = ( ( (x + ((z + 1000) % 4) / 4.0) * dObjCoordsFactor ) * object_edgeSizeOverall *2) 	+ world_edgeSizeOverall / 2.0;
	C[1] = ( ( (y + ((z + 1000) % 4) / 4.0) * dObjCoordsFactor ) * object_edgeSizeOverall *2) 	+ world_edgeSizeOverall / 2.0;
	C[2] = ( z * 2 * object_edgeSizeOverall)		  					+ world_edgeSizeOverall / 2.0;
	
	CObject* p = cube;
	switch( (x + 100 + (y + 100) * 201 + (z+50) * 201 * 201) % 5   )
	{
	  case 0:   p = cube;
	    break;
	  case 1:   p = sphere;
	    break;
	  case 2:   p = sphere_2;
	    break;
	  case 3:   p = parallelipipede;
	    break;
	  case 4:   p = taurus;
	    break;
	}
	  
	//p = parallelipipede;
	  
	
	TVeryFinalType::TBaseType wrapper = new 
	  CObject_Wrapper<BaseType, TFloat, 3, CColorRGBA, BaseType, LosType, bNormalizeLOS, CObject>	(
		  C,
		  object_edgeSizeOverall*2.5,
		  p
		);
	
	world->AddVolumeFinalItem<TVeryFinalType::TBaseType>(
	      wrapper, wrapper->m_myWorldCoordinates, 
	      object_edgeSizeOverall*2.5,
	      world_FirstSubLevel_EdgeSize);
      }
    }
  }
  //now = time(0);
  dur.stop();
  printf("\n");
  printf("DT = %lf, %i Objects added\n", dur.get().count(), nO);
  getrusage(RUSAGE_SELF, &_ru); printf("Current memory usage = %lf MB\n",  _ru.ru_maxrss / 1024.0);
  
  
/**/
  printf("Debug 2.1\n"); fflush(stdout);  
  CMTRenderer<BaseType, TFloat, 3, LosType, bNormalizeLOS> mtRenderer(camera, bitmap);  
  printf("Debug 2.2\n"); fflush(stdout);  
  mtRenderer.Init(8);  
  //then = time(0);
  dur.clear(); dur.start();
  for (int i = 24; i < 50; i++)
  {
    printf("rendering image %i, CamZ=%7.1lf, ObjZ=%7.1lf, DiffZ=%7.1lf\n", i, 
	   (0.06 - (175 + 75 + i * 25. / 200.) * 35. / 200. / 1200.0)  * world_edgeSizeOverall, 
	   (10 * 1.1 * object_edgeSizeOverall),
	   (0.06 - (175 + 75 + i * 25. / 200.) * 35. / 200. / 1200.0)  * world_edgeSizeOverall - ( 10 * 1.1 * object_edgeSizeOverall)
	  );
    
   
    cameraCoords[0] = (	0.500f	)  * world_edgeSizeOverall;
    cameraCoords[1] = (	0.500f	)  * world_edgeSizeOverall;
    //cameraCoords[2] = (	0.500f	)  * world_edgeSizeOverall - (300 + i * 0.5) * object_edgeSizeOverall;
    cameraCoords[2] = (	0.500f	)  * world_edgeSizeOverall - (i * 0.1) * object_edgeSizeOverall;
    
    mtRenderer.Render(camera, bitmap);
    
    //if (false)
    {
      BITMAPINFO bitmapinfo;
      memset(&bitmapinfo, 0, sizeof(bitmapinfo));
      bitmapinfo.bmiHeader.biSize   = sizeof(bitmapinfo);
      bitmapinfo.bmiHeader.biWidth  = camera->GetResolution()[0];
      bitmapinfo.bmiHeader.biHeight = camera->GetResolution()[1];
      bitmapinfo.bmiHeader.biPlanes = 1;
      bitmapinfo.bmiHeader.biBitCount = sizeof(TRGB)*8;
      bitmapinfo.bmiHeader.biSizeImage = bitmapinfo.bmiHeader.biWidth * bitmapinfo.bmiHeader.biHeight * (bitmapinfo.bmiHeader.biBitCount / 8);
     
      char fn[128];
      sprintf(fn, "result-%03i.bmp", i);
      SaveDIBitmap(fn, &bitmapinfo, (char*)bitmap);
    }
  }
  mtRenderer.Uninit();
  //now = time(0);
  dur.stop();
  printf("DT = %lf\n", dur.get().count());
  
  getrusage(RUSAGE_SELF, &_ru);
  printf("Current memory usage = %lf MB\n",  _ru.ru_maxrss / 1024.0);
  
  printf("llNSAR=%lli\n", llNSAR);

  
  for (int i = 0 ; i < 6 ; i++)
  {
    double sum = 0;
    printf("%2i:", i);
    for (int j = 0 ; j < 8 ; j++)
    {
      printf("[%2i=%8i ", durations[i][j].getRec(), durations[i][j].getCount());
      durations[i][j].stop_all();
      printf("%7.4lf ] ", durations[i][j].get().count() );
      sum += durations[i][j].get().count();
    }
    printf(" sum = %4.1lf\n", sum);

    if (sum == 0)
      sum = 1;
    
    printf("%2i:", i);
    for (int j = 0 ; j < 8 ; j++)
    {
      printf("[%2i=%8i ", durations[i][j].getRec(), durations[i][j].getCount());
      durations[i][j].stop_all();
      printf("%7.4lf ] ", durations[i][j].get().count() / dur.get().count());
    }
    printf("\n");
  }
  
  {	int k; scanf("%i", &k);  	}
  return 0;
}

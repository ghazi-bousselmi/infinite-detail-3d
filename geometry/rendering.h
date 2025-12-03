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

#include <stdio.h>
#include <stdlib.h>

#include <cml/cml.h>
#include <cml/vector.h>
#include <cml/vector/fixed.h>

#include "base.h"
#include "../camera/camera.h"

template<typename TSize, typename TFloat, int N, typename TColor, typename TCameraElement, typename TCameraLOSElement, bool bCamerabNormalizeLOS>
struct STRenderingData
{
public:
  
  typename CAbstractCamera<TCameraElement, TFloat, N, TCameraLOSElement, bCamerabNormalizeLOS>::STSpaceSurfacePoint* cameraRay;

  TFloat fSolidAngleRadiusFactor;
  TFloat currentSearchZ;	// world frame : current point = cameraRay.spacePoint + currentSearchZ * cameraRay.lineOfSight
  TFloat currentFoundZ;		// the closest point to the camera (along the lineOfSight that we have already found
  TFloat currentMaxZ;		// the farthest point from the camera (that we are allowed to look into)
  __out TColor color; 		// if we find any match, this is the color of it
  bool bVerbose;

  
  //cml::vector<TFloat, cml::fixed<N> > 	alternateSpacePoint;		// to be used in all rendering: this would contain any adjustment set up by the outermost container coordinates system
  cml::vector<TFloat, cml::fixed<N> > 		cameraPoint;			// to be used when manipulating coordinates across coordinate systems
										// this holds the cumulative offsets needed for all root bounding boxes (applies only to outermost containers) 
  

  ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  typedef struct {
    TFloat	fZ;			// the max Z at which the contained cuboids are skipped, with enough space on the edges so that adjacent camera rays are guaranteed to yield the same skipping
    TFloat	fSolidAngleRatio;	// must be >= 2.0, so that for adjacent camera rays, we are sure to get the same results
  } 
  STRenderingData_ZOptimization;
  
  typedef unsigned long long int ULLI;

  typedef std::unordered_map<ULLI, STRenderingData_ZOptimization >			TZOptimization_map;
  typedef std::vector<std::unordered_map<ULLI, STRenderingData_ZOptimization >	>	TZOptimization;
  typedef std::vector<std::unordered_set<ULLI>	>					TZPresence;
  TZOptimization*	prevZOptimization;
  TZOptimization*	curZOptimization;
  TZPresence*		curPresence;
};


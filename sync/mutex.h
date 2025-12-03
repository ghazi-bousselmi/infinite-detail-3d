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

#include <pthread.h>
#include <stdio.h>
#include <time.h>


class CMutex
{
public:
   CMutex();
   virtual ~CMutex();
   
   bool Lock();
   bool Unlock();
   bool UnLock() { return Unlock(); }
   bool TryLock();
   
protected:
  pthread_mutex_t m_mutex;
};


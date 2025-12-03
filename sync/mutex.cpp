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

#include "mutex.h"

CMutex::CMutex()
{
  pthread_mutex_init(&m_mutex, NULL);
}
CMutex::~CMutex()
{
  pthread_mutex_destroy(&m_mutex);
}

bool CMutex::Lock()
{
  int n = pthread_mutex_lock(&m_mutex);
  return (n == 0);
}
bool CMutex::Unlock()
{
  int n = pthread_mutex_unlock(&m_mutex);
  return (n == 0);
}
bool CMutex::TryLock()
{
  int n = pthread_mutex_trylock(&m_mutex);
  return (n == 0); 
}


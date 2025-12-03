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

#include "semaphore.h"

CSemaphore::CSemaphore(bool bShared, int nInitialValue)
{
  sem_init(&m_sem, bShared, nInitialValue);
}
CSemaphore::~CSemaphore()
{
  sem_destroy(&m_sem);
}

bool CSemaphore::Wait()
{
  return !sem_wait(&m_sem);
}
bool CSemaphore::Up()
{
  return !sem_post(&m_sem);
}

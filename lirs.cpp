// Annabelle Marie Lozano
// LIRS Cache Implementation

#include "lirs.h"
#include <iostream>
#include <fstream>
#include <algorithm>

// constructor
LIRSCache::LIRSCache(int csize)
{
    this->csize = std::max(0, csize);

    // reserve approximately 1% of cache for HIR pages
    hirSize = (this->csize > 0)
        ? std::max(1, this->csize / 100) : 0;

    lirSize = this->csize - hirSize;
    lirCount = 0;

    calls = 0;
    total_calls = 0;
    hits = 0;
    total_hits = 0;
    readHits = 0;
    writeHits = 0;
    evictedDirtyPage = 0;
    migration = 0;
    total_migration = 0;

    std::cout << "LIRS Algorithm is used" << std::endl;
    std::cout << "Cache size is: " << this->csize << std::endl;
}

// destructor
LIRSCache::~LIRSCache()
{
    stackS.clear();
    queueQ.clear();
    stackMap.clear();
    queueMap.clear();
    pageState.clear();
    accessType.clear();
}

// remove a page from stack S
void LIRSCache::removeFromStack(long long int x)
{
    if(stackMap.find(x) != stackMap.end())
    {
        stackS.erase(stackMap[x]);
        stackMap.erase(x);
    }
}

// remove a page from queue Q
void LIRSCache::removeFromQueue(long long int x)
{
    if(queueMap.find(x) != queueMap.end())
    {
        queueQ.erase(queueMap[x]);
        queueMap.erase(x);
    }
}

// move a page to the top of stack S
void LIRSCache::moveToStackTop(long long int x)
{
    removeFromStack(x);

    stackS.push_front(x);
    stackMap[x] = stackS.begin();
}

// move a resident HIR page to the front of queue Q
void LIRSCache::moveToQueueFront(long long int x)
{
    removeFromQueue(x);

    queueQ.push_front(x);
    queueMap[x] = queueQ.begin();
}

// remove HIR pages from the bottom of stack S
void LIRSCache::pruneStack()
{
    while(!stackS.empty())
    {
        long long int last = stackS.back();

        // stop when the bottom page is LIR
        if(pageState.at(last) == LIR)
        {
            break;
        }

        // remove non-resident page history
        if(pageState.at(last) == HIR_NON_RESIDENT)
        {
            pageState.erase(last);
        }

        removeFromStack(last);
    }
}

// evict the least recently used resident HIR page
void LIRSCache::evictHIR()
{
    if(queueQ.empty())
    {
        return;
    }

    long long int last = queueQ.back();

    // count dirty page eviction
    if(accessType.at(last) == "Write")
    {
        evictedDirtyPage++;
    }

    removeFromQueue(last);
    accessType.erase(last);

    // retain history if page is still in stack S
    if(stackMap.find(last) != stackMap.end())
    {
        pageState[last] = HIR_NON_RESIDENT;
    }
    else
    {
        pageState.erase(last);
    }
}

// demote the bottom LIR page to resident HIR
void LIRSCache::demoteLIR()
{
    pruneStack();

    if(stackS.empty())
    {
        return;
    }

    long long int last = stackS.back();

    // change LIR page to resident HIR
    pageState[last] = HIR_RESIDENT;
    lirCount--;

    // move demoted page into queue Q
    moveToQueueFront(last);

    // remove demoted page from stack S
    removeFromStack(last);

    pruneStack();
}

// refer to a page in the cache
void LIRSCache::refer(long long int x, string rwtype)
{
    calls++;
    total_calls++;

    // handle zero capacity
    if(csize <= 0)
    {
        return;
    }

    // check if page is in stack S
    bool inStack = stackMap.find(x) != stackMap.end();

    // check if page is resident in cache
    bool resident = pageState.find(x) != pageState.end()
        && pageState.at(x) != HIR_NON_RESIDENT;

    // cache hit
    if(resident)
    {
        hits++;
        total_hits++;

        if(rwtype == "Read")
        {
            readHits++;
        }
        else
        {
            writeHits++;

            // page remains dirty until eviction
            accessType[x] = "Write";
        }

        // case 1: reference to a LIR page
        if(pageState.at(x) == LIR)
        {
            moveToStackTop(x);
            pruneStack();
        }

        // case 2: reference to a resident HIR page
        else
        {
            // promote HIR page if it is in stack S
            if(inStack && lirSize > 0)
            {
                removeFromQueue(x);

                pageState[x] = LIR;
                lirCount++;

                moveToStackTop(x);

                // maintain LIR capacity
                if(lirCount > lirSize)
                {
                    demoteLIR();
                }
            }
            else
            {
                // page remains resident HIR
                moveToStackTop(x);
                moveToQueueFront(x);
            }

            pruneStack();
        }
    }

    // cache miss
    else
    {
        // evict resident HIR page if cache is full
        if(lirCount + static_cast<int>(queueQ.size())
            >= csize)
        {
            evictHIR();
        }

        // case 3: reference to a non-resident HIR page
        if(inStack && lirSize > 0)
        {
            // promote page to LIR
            pageState[x] = LIR;
            lirCount++;

            moveToStackTop(x);

            // maintain LIR capacity
            if(lirCount > lirSize)
            {
                demoteLIR();
            }
        }

        // case 4: fill available LIR space
        else if(lirCount < lirSize)
        {
            pageState[x] = LIR;
            lirCount++;

            moveToStackTop(x);
        }

        // case 5: reference to a new HIR page
        else
        {
            pageState[x] = HIR_RESIDENT;

            moveToStackTop(x);
            moveToQueueFront(x);
        }

        // record read-write type of inserted page
        accessType[x] = rwtype;

        migration++;
        total_migration++;

        pruneStack();
    }
}

// display contents of stack S and queue Q
void LIRSCache::display()
{
    std::cout << "Stack S: ";

    for(auto it = stackS.begin(); it != stackS.end(); it++)
    {
        std::cout << *it << " ";
    }

    std::cout << std::endl;

    std::cout << "Queue Q: ";

    for(auto it = queueQ.begin(); it != queueQ.end(); it++)
    {
        std::cout << *it << " ";
    }

    std::cout << std::endl;
}

// print cache hit results
void LIRSCache::cachehits()
{
    double hitRatio = (calls > 0)
        ? static_cast<double>(hits) / calls : 0;

    double readHitRatio = (calls > 0)
        ? static_cast<double>(readHits) / calls : 0;

    double writeHitRatio = (calls > 0)
        ? static_cast<double>(writeHits) / calls : 0;

    std::cout << "calls: " << calls
              << ", hits: " << hits
              << ", readHits: " << readHits
              << ", writeHits: " << writeHits
              << ", evictedDirtyPage: "
              << evictedDirtyPage;

    // write experimental results to file
    std::ofstream myfile;

    myfile.open("ExperimentalResult.txt", std::ios::app);

    myfile << "LIRS CacheSize " << csize
           << " calls " << calls
           << " hits " << hits
           << " hitRatio " << hitRatio
           << " readHits " << readHits
           << " readHitRatio " << readHitRatio
           << " writeHits " << writeHits
           << " writeHitRatio " << writeHitRatio
           << " evictedDirtyPage " << evictedDirtyPage
           << std::endl;

    myfile.close();
}

// reset current cache statistics
void LIRSCache::refresh()
{
    calls = 0;
    hits = 0;
    readHits = 0;
    writeHits = 0;
    evictedDirtyPage = 0;
    migration = 0;
}

// print total cache statistics
void LIRSCache::summary()
{
    std::cout << "total calls: " << total_calls
              << ", total hits: " << total_hits
              << ", total migration: "
              << total_migration << std::endl;
}

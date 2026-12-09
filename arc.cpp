//Annabelle Marie Lozano
//ARC Cache Implementation

#include "arc.h"
#include <iostream>
#include <fstream>
#include <algorithm>

// Constructor
ARCCache::ARCCache(int csize)
{
    this->csize = std::max(0, csize);

    // Initialize adaptive parameter
    p = 0;

    // Initialize cache statistics
    calls = 0;
    total_calls = 0;

    hits = 0;
    total_hits = 0;

    readHits = 0;
    writeHits = 0;
    evictedDirtyPage = 0;

    migration = 0;
    total_migration = 0;

    std::cout << "ARC Algorithm is used" << std::endl;
    std::cout << "Cache size is: " << this->csize << std::endl;
}

// Destructor
ARCCache::~ARCCache()
{
    // Clear resident lists
    T1.clear();
    T2.clear();

    // Clear ghost lists
    B1.clear();
    B2.clear();

    // Clear hash maps
    T1Map.clear();
    T2Map.clear();
    B1Map.clear();
    B2Map.clear();

    // Clear read/write tracking
    accessType.clear();
}

// Remove a page from a specified list and hash map
void ARCCache::removePage(
    long long int x,
    std::list<long long int>& cacheList,
    std::unordered_map<long long int,
        std::list<long long int>::iterator>& cacheMap)
{
    auto it = cacheMap.find(x);

    if (it != cacheMap.end())
    {
        cacheList.erase(it->second);
        cacheMap.erase(it);
    }
}

// Insert a page at the MRU position of a list
void ARCCache::insertPage(
    long long int x,
    std::list<long long int>& cacheList,
    std::unordered_map<long long int,
        std::list<long long int>::iterator>& cacheMap)
{
    // Remove existing entry if present
    removePage(x, cacheList, cacheMap);

    // Insert page at the front of the list
    cacheList.push_front(x);

    // Store iterator in the hash map
    cacheMap[x] = cacheList.begin();
}

// Record dirty page eviction and remove access metadata
void ARCCache::evictPage(long long int x)
{
    auto it = accessType.find(x);

    if (it != accessType.end())
    {
        if (it->second == "Write")
        {
            evictedDirtyPage++;
        }

        accessType.erase(it);
    }
}

// Determine which resident list to evict from
void ARCCache::replace(long long int x)
{
    // Check whether the requested page is in B2
    bool inB2 = B2Map.find(x) != B2Map.end();

    // Determine whether to evict from T1
    if (!T1.empty() &&
        ((static_cast<int>(T1.size()) > p) ||
        (inB2 && static_cast<int>(T1.size()) == p)))
    {
        // Select the LRU page from T1
        long long int victim = T1.back();

        // Record eviction and remove access metadata
        evictPage(victim);

        // Remove page from T1
        removePage(victim, T1, T1Map);

        // Add page identifier to B1
        insertPage(victim, B1, B1Map);
    }
    else if (!T2.empty())
    {
        // Select the LRU page from T2
        long long int victim = T2.back();

        // Record eviction and remove access metadata
        evictPage(victim);

        // Remove page from T2
        removePage(victim, T2, T2Map);

        // Add page identifier to B2
        insertPage(victim, B2, B2Map);
    }
}

// Process an incoming cache request
void ARCCache::refer(long long int x, string rwtype)
{
    // Update request statistics
    calls++;
    total_calls++;

    // Handle invalid or zero cache capacity
    if (csize <= 0)
    {
        return;
    }

    // Determine which list contains the requested page
    bool inT1 = T1Map.find(x) != T1Map.end();
    bool inT2 = T2Map.find(x) != T2Map.end();
    bool inB1 = B1Map.find(x) != B1Map.end();
    bool inB2 = B2Map.find(x) != B2Map.end();


    // CASE 1: Cache hit in T1 or T2
    if (inT1 || inT2)
    {
        hits++;
        total_hits++;

        // Update read/write hit statistics
        if (rwtype == "Read")
        {
            readHits++;
        }
        else
        {
            writeHits++;
            accessType[x] = "Write";
        }

        // Remove page from its current resident list
        if (inT1)
        {
            removePage(x, T1, T1Map);
        }
        else
        {
            removePage(x, T2, T2Map);
        }

        // Move page to MRU position of T2
        insertPage(x, T2, T2Map);

        return;
    }


    // CASE 2: Ghost hit in B1
    else if (inB1)
    {
        // Increase adaptive target to favor recency
        int delta = std::max(
            1,
            static_cast<int>(B2.size() / B1.size())
        );

        p = std::min(csize, p + delta);

        // Make room for incoming page
        replace(x);

        // Remove page identifier from B1
        removePage(x, B1, B1Map);

        // Insert page into T2
        insertPage(x, T2, T2Map);
    }


    // CASE 3: Ghost hit in B2
    else if (inB2)
    {
        // Decrease adaptive target to favor frequency
        int delta = std::max(
            1,
            static_cast<int>(B1.size() / B2.size())
        );

        p = std::max(0, p - delta);

        // Make room for incoming page
        replace(x);

        // Remove page identifier from B2
        removePage(x, B2, B2Map);

        // Insert page into T2
        insertPage(x, T2, T2Map);
    }


    // CASE 4: Page is not in any ARC list
    else
    {
        int L1Size = static_cast<int>(
            T1.size() + B1.size()
        );

        int totalSize = static_cast<int>(
            T1.size() + T2.size() +
            B1.size() + B2.size()
        );

        // Case 4A: T1 and B1 together equal cache capacity
        if (L1Size == csize)
        {
            if (static_cast<int>(T1.size()) < csize)
            {
                // Remove LRU ghost entry from B1
                long long int victim = B1.back();
                removePage(victim, B1, B1Map);

                // Make room in resident cache
                replace(x);
            }
            else
            {
                // T1 occupies the entire resident cache
                long long int victim = T1.back();

                // Evict directly without adding to B1
                evictPage(victim);
                removePage(victim, T1, T1Map);
            }
        }

        // Case 4B: T1 and B1 are below cache capacity
        else if (L1Size < csize)
        {
            if (totalSize >= csize)
            {
                // Limit total ARC directory size to 2c
                if (totalSize == 2LL * csize)
                {
                    // Remove oldest entry from B2
                    long long int victim = B2.back();
                    removePage(victim, B2, B2Map);
                }

                // Make room in resident cache
                replace(x);
            }
        }

        // Insert new page into T1
        insertPage(x, T1, T1Map);
    }

    // Record access type for newly loaded resident page
    accessType[x] = rwtype;

    // Update migration statistics
    migration++;
    total_migration++;
}

// Display ARC cache contents
void ARCCache::display()
{
    std::cout << "Adaptive parameter p: " << p << std::endl;

    std::cout << "T1 (Resident Recency): ";
    for (auto x : T1)
    {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    std::cout << "T2 (Resident Frequency): ";
    for (auto x : T2)
    {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    std::cout << "B1 (Ghost Recency): ";
    for (auto x : B1)
    {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    std::cout << "B2 (Ghost Frequency): ";
    for (auto x : B2)
    {
        std::cout << x << " ";
    }
    std::cout << std::endl;
}

// Calculate and report cache statistics
void ARCCache::cachehits()
{
    double hitRatio = 0.0;
    double readHitRatio = 0.0;
    double writeHitRatio = 0.0;

    // Avoid division by zero
    if (calls > 0)
    {
        hitRatio = static_cast<double>(hits) / calls;
        readHitRatio = static_cast<double>(readHits) / calls;
        writeHitRatio = static_cast<double>(writeHits) / calls;
    }

    // Print cache statistics
    std::cout << "calls: " << calls
              << ", hits: " << hits
              << ", readHits: " << readHits
              << ", writeHits: " << writeHits
              << ", evictedDirtyPage: " << evictedDirtyPage
              << std::endl;

    // Append results to experimental results file
    std::ofstream result(
        "ExperimentalResult.txt",
        std::ios_base::app
    );

    if (result.is_open())
    {
        result << "ARC"
               << " CacheSize " << csize
               << " calls " << calls
               << " hits " << hits
               << " hitRatio " << hitRatio
               << " readHits " << readHits
               << " readHitRatio " << readHitRatio
               << " writeHits " << writeHits
               << " writeHitRatio " << writeHitRatio
               << " evictedDirtyPage " << evictedDirtyPage
               << std::endl;

        result.close();
    }
}

// Reset current cache statistics
void ARCCache::refresh()
{
    calls = 0;
    hits = 0;

    readHits = 0;
    writeHits = 0;
    evictedDirtyPage = 0;

    migration = 0;
}

// Display cumulative cache statistics
void ARCCache::summary()
{
    std::cout << "Total calls: " << total_calls
              << std::endl;

    std::cout << "Total hits: " << total_hits
              << std::endl;

    std::cout << "Total migration: " << total_migration
              << std::endl;
}


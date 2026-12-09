
//Annabelle Marie Lozano
//LFU Cache Implementation

#include <list>
#include <unordered_map>
#include <iostream>
#include <fstream>
#include <string>
#include "lfu.h"

using namespace std;

LFUCache::LFUCache(int n) {
    csize = n;
    minFreq = 0;    // "minFreq" records the minimum frequency of the cached keys

    hits = 0;       // "hits" records the number of cache hits
    total_hits = 0;
    calls = 0;      // "calls" records the number of total calls
    total_calls = 0;
    migration = 0;  // "migration" records the number of pages migrated into the cache
    total_migration = 0;

    readHits = 0;
    writeHits = 0;
    evictedDirtyPage = 0;

    std::cout << "LFU Algorithm is used" << std::endl;
    std::cout << "Cache size is: " << csize << std::endl;
}

LFUCache::~LFUCache() {
    csize = 0;
    minFreq = 0;

    hits = 0;
    total_hits = 0;
    calls = 0;
    total_calls = 0;
    migration = 0;
    total_migration = 0;

    readHits = 0;
    writeHits = 0;
    evictedDirtyPage = 0;

    // clear the cached keys and their corresponding references
    accessType.clear();
    ma.clear();
    frequency.clear();
    freqList.clear();
}

void LFUCache::refer(long long int x, string rwtype) {
    calls++;
    total_calls++;

    // check if the cache has a valid capacity
    if (csize <= 0) {
        return;
    }

    // if reference is not cached
    if (ma.find(x) == ma.end()) {

        // if cache is full
        if (ma.size() == static_cast<size_t>(csize)) {

            // evict the least frequently used key
            // if multiple keys have the same frequency, evict the least recently used key
            long long int last = freqList[minFreq].back();

            // check if the evicted page is a dirty page
            if (accessType[last] == "Write") {
                evictedDirtyPage++;
            }

            // evict the least frequently used key from its corresponding list
            freqList[minFreq].pop_back();

            // remove the frequency list if there are no keys in the list
            if (freqList[minFreq].empty()) {
                freqList.erase(minFreq);
            }

            // evict the key and its corresponding information from the unordered_maps
            ma.erase(last);
            frequency.erase(last);
            accessType.erase(last);
        }

        // if reference is not cached, initialize the frequency of the key to 1
        frequency[x] = 1;

        // insert the new reference into the front of frequency list 1
        freqList[1].push_front(x);

        // store the iterator of the new reference in ma
        ma[x] = freqList[1].begin();

        // record read-write type of cached page
        accessType[x] = rwtype;

        // update the minimum frequency since the new reference has a frequency of 1
        minFreq = 1;

        // if reference is not cached, then it must be migrated into the cache
        migration++;
        total_migration++;
    }

    // if reference is cached
    else {
        hits++;
        total_hits++;

        if (rwtype == "Read") {
            readHits++;
        } else {
            writeHits++;
            accessType[x] = "Write";
        }

        // get the current frequency of the cached key
        long long int oldFreq = frequency[x];

        // remove the reference from its current frequency list by its corresponding iterator
        freqList[oldFreq].erase(ma[x]);

        // if there are no keys remaining in the frequency list
        if (freqList[oldFreq].empty()) {

            // remove the empty frequency list
            freqList.erase(oldFreq);

            // if the removed frequency is the minimum frequency, update minFreq
            if (minFreq == oldFreq) {
                minFreq++;
            }
        }

        // increase the frequency of the cached key
        frequency[x]++;
        long long int newFreq = frequency[x];

        // update the cache table by inserting the reference into the front of its new frequency list
        freqList[newFreq].push_front(x);

        // update the corresponding iterator of the cached key
        ma[x] = freqList[newFreq].begin();
    }
}

void LFUCache::display() {
    // print the cached keys and their corresponding frequencies
    for (const auto& bucket : freqList) {

        std::cout << "Frequency " << bucket.first << ": ";

        // print the keys stored in the current frequency list
        for (long long int key : bucket.second) {
            std::cout << key << " ";
        }

        std::cout << std::endl;
    }
}

void LFUCache::cachehits() {
    // calculate the cache hit ratio, read hit ratio, and write hit ratio
    double hitRatio = 0.0;
    double readHitRatio = 0.0;
    double writeHitRatio = 0.0;

    // check the number of calls to avoid division by zero
    if (calls > 0) {
        hitRatio = static_cast<double>(hits) / calls;
        readHitRatio = static_cast<double>(readHits) / calls;
        writeHitRatio = static_cast<double>(writeHits) / calls;
    }

    // print the number of total cache calls, hits, and evicted dirty pages
    std::cout << "calls: " << calls
              << ", hits: " << hits
              << ", readHits: " << readHits
              << ", writeHits: " << writeHits
              << ", evictedDirtyPage: " << evictedDirtyPage
              << std::endl;

    // write the experimental results into ExperimentalResult.txt
    std::ofstream result("ExperimentalResult.txt", std::ios_base::app);

    if (result.is_open()) {
        result << "LFU "
               << "CacheSize " << csize
               << " calls " << calls
               << " hits " << hits
               << " hitRatio " << hitRatio
               << " readHits " << readHits
               << " readHitRatio " << readHitRatio
               << " writeHits " << writeHits
               << " writeHitRatio " << writeHitRatio
               << " evictedDirtyPage " << evictedDirtyPage
               << "\n";
    }

    result.close();
}

void LFUCache::refresh() {
    // when a new query is start, reset the current cache statistics to zero
    calls = 0;
    hits = 0;
    migration = 0;

    readHits = 0;
    writeHits = 0;
    evictedDirtyPage = 0;
}

void LFUCache::summary() {
    // print the number of total cache calls, hits, and migrations
    std::cout << "the total number of cache hits is: "
              << total_hits << std::endl;

    std::cout << "the total number of total refered calls is: "
              << total_calls << std::endl;

    std::cout << "the total number of cache migrations is: "
              << total_migration << std::endl;
}

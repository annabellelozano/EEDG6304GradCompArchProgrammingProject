// Annabelle Marie Lozano
// LFU Cache Header File

#ifndef LFU_H
#define LFU_H

#include <list>
#include <unordered_map>
#include <string>

using namespace std;

class LFUCache
{
    // max capacity of cache
    int csize;

    // min frequency currently in cache
    long long int minFreq;

    // stores the access frequency of each cached key
    unordered_map<long long int, long long int> frequency;

    // stores cached keys grouped by frequency
    unordered_map<long long int, list<long long int>> freqList;

    // stores the iterator of each cached key
    unordered_map<long long int, list<long long int>::iterator> ma;

    // records read-write type of cached page
    unordered_map<long long int, string> accessType;

    // counts cache calls and hits
    long long int calls, total_calls;
    long long int hits, total_hits;

    long long int readHits;
    long long int writeHits;
    long long int evictedDirtyPage;

    long long int migration, total_migration;

public:
    LFUCache(int);
    ~LFUCache();

    void refer(long long int, string);
    void display();

    // summarizes results
    void cachehits();

    void refresh();
    void summary();
};

#endif

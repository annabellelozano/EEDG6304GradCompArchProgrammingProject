//Annabelle Marie Lozano
//ARC Cache Header File

#ifndef ARC_H
#define ARC_H

#include <list>
#include <unordered_map>
#include <string>

using namespace std;

class ARCCache
{
    // Maximum cache capacity
    int csize;

    // Adaptive target size for T1
    int p;

    // Resident cache lists
    std::list<long long int> T1;
    std::list<long long int> T2;

    // Ghost cache lists
    std::list<long long int> B1;
    std::list<long long int> B2;

    // Hash maps storing list iterators
    std::unordered_map<long long int,
        std::list<long long int>::iterator> T1Map;

    std::unordered_map<long long int,
        std::list<long long int>::iterator> T2Map;

    std::unordered_map<long long int,
        std::list<long long int>::iterator> B1Map;

    std::unordered_map<long long int,
        std::list<long long int>::iterator> B2Map;

    // Record read/write type of cached pages
    std::unordered_map<long long int, string> accessType;

    // Cache statistics
    long long int calls, total_calls;
    long long int hits, total_hits;

    long long int readHits;
    long long int writeHits;
    long long int evictedDirtyPage;

    long long int migration, total_migration;

    // ARC helper functions
    void replace(long long int);

    void removePage(
        long long int,
        std::list<long long int>&,
        std::unordered_map<long long int,
            std::list<long long int>::iterator>&
    );

    void insertPage(
        long long int,
        std::list<long long int>&,
        std::unordered_map<long long int,
            std::list<long long int>::iterator>&
    );

    void evictPage(long long int);

public:

    ARCCache(int);
    ~ARCCache();

    void refer(long long int, string);
    void display();

    // Summary results
    void cachehits();

    void refresh();
    void summary();
};

#endif
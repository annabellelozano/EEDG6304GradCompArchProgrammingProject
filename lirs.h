// Annabelle Marie Lozano
// LIRS Cache Header File

#ifndef LIRS_H
#define LIRS_H

#include <list> 
#include <unordered_map>
#include <string>

using namespace std;

class LIRSCache 
{
    // possible states of a page
    enum PageState 
    {
        LIR,
        HIR_RESIDENT,
        HIR_NON_RESIDENT
    };

    // max capacity of cache
    int csize;

    // max number of LIR and HIR resident pages
    int lirSize;
    int hirSize;

    // current numbere of LIR pages
    int lirCount;

    // stack S: stores page refrence history
    std::list<long long int> stackS;

    // queue Q: stores resident HIR pages
    std::list<long long int> queueQ;

    // store refrences of keys in stack S
    std::unordered_map<long long int,
        std::list<long long int>::iterator> stackMap;

    // stores refrences of keys in queue Q
    std::unordered_map<long long int,
        std::list<long long int>::iterator> queueMap;

    // record the current state of each page
    std::unordered_map<long long int, PageState> pageState;

    // record read-write type of cached page 
    std::unordered_map<long long int, string> accessType;

    // count cache hits
    long long int calls, total_calls;
    long long int hits, total_hits;

    long long int readHits;
    long long int writeHits;
    long long int evictedDirtyPage;

    long long int migration, total_migration; 

    // move a page to the top of stack S
    void moveToStackTop(long long int);

    // move a resident HIR page to the front of queue Q
    void moveToQueueFront(long long int);

    // remove a page from stack S
    void removeFromStack(long long int);

    // remove a page from queue Q
    void removeFromQueue(long long int);

    // remove HIR pages from the bottom of stack S
    void pruneStack();

    // evict the least recently used resident HIR page
    void evictHIR();

    // demote the bottom LIR page to resident HIR
    void demoteLIR();

public:
    LIRSCache(int);
    ~LIRSCache();
    void refer(long long int, string);
    void display();

    // summary resilts
    void cachehits();

    void refresh();
    void summary();
    
};

#endif  
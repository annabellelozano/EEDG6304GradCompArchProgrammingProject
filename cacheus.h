// Annabelle Marie Lozano
// CACHEUS Cache Header File

#ifndef CACHEUS_H
#define CACHEUS_H

#include <list>
#include <unordered_map>
#include <set>
#include <string>
#include <random>

using namespace std;

class CACHEUSCache
{
    //========================================
    // Cache Configuration
    //========================================

    int csize;
    long long int currentTime;

    enum Expert
    {
        BOTH = -1,
        SR_LRU = 0,
        CR_LFU = 1
    };

    struct CacheEntry
    {
        long long int frequency;
        long long int lastAccess;
        bool inS;
        bool isDemoted;
        bool isNew;
        bool isDirty;
    };

    unordered_map<long long int, CacheEntry> residentPages;


    //========================================
    // Expert 1: SR-LRU
    //========================================

    list<long long int> S;
    list<long long int> Q;

    unordered_map<long long int,
        list<long long int>::iterator> SMap;

    unordered_map<long long int,
        list<long long int>::iterator> QMap;

    int sLimit;
    int qLimit;

    int demotedCount;
    int newHistoryCount;


    //========================================
    // Expert 2: CR-LFU
    //========================================

    struct FrequencyEntry
    {
        long long int page;
        long long int frequency;
        long long int lastAccess;
    };

    struct FrequencyCompare
    {
        bool operator()(const FrequencyEntry& a,
                        const FrequencyEntry& b) const
        {
            // Lowest frequency has highest eviction priority
            if (a.frequency != b.frequency)
                return a.frequency < b.frequency;

            // MRU tie-breaking
            if (a.lastAccess != b.lastAccess)
                return a.lastAccess > b.lastAccess;

            return a.page < b.page;
        }
    };

    set<FrequencyEntry, FrequencyCompare> frequencySet;


    //========================================
    // Eviction Histories
    //========================================

    struct HistoryEntry
    {
        long long int frequency;
        long long int evictionTime;
        bool isNew;
    };

    int historySize;

    list<long long int> lruHistory;
    list<long long int> lfuHistory;

    unordered_map<long long int, HistoryEntry> lruHistoryData;
    unordered_map<long long int, HistoryEntry> lfuHistoryData;

    unordered_map<long long int,
        list<long long int>::iterator> lruHistoryMap;

    unordered_map<long long int,
        list<long long int>::iterator> lfuHistoryMap;


    //========================================
    // Adaptive Learning Mechanism
    //========================================

    double weightLRU;
    double weightLFU;

    double learningRate;
    double initialLearningRate;
    double currentLearningRate;
    double previousLearningRate;

    double previousHitRate;
    double previousHitRateDifference;

    int learningPeriod;
    long long int periodHits;

    int zeroHitRateCount;
    int negativeHitRateCount;

    mt19937 randomGenerator;
    uniform_real_distribution<double> randomDistribution;


    //========================================
    // Performance Statistics
    //========================================

    long long int calls, total_calls;
    long long int hits, total_hits;

    long long int readHits;
    long long int writeHits;
    long long int evictedDirtyPage;

    long long int migration, total_migration;


    //========================================
    // Additional CACHEUS Statistics
    //========================================

    long long int lruEvictions;
    long long int lfuEvictions;
    long long int agreedEvictions;

    long long int lruHistoryHits;
    long long int lfuHistoryHits;

    long long int learningRateUpdates;


    //========================================
    // SR-LRU Helper Functions
    //========================================

    void moveToS(long long int);
    void moveToQ(long long int);

    void removeFromS(long long int);
    void removeFromQ(long long int);

    void demotePage();
    void limitStack();
    void adjustSize(bool);

    void hitInS(long long int);
    void hitInQ(long long int);


    //========================================
    // CR-LFU Helper Functions
    //========================================

    void insertFrequency(long long int);
    void removeFrequency(long long int);
    void updateFrequency(long long int);

    long long int getLRUVictim();
    long long int getLFUVictim();


    //========================================
    // Eviction History Helper Functions
    //========================================

    void addToHistory(long long int, Expert,
                      const CacheEntry&);

    void removeFromHistory(long long int, Expert);

    void hitInLRUHistory(long long int, string);
    void hitInLFUHistory(long long int, string);


    //========================================
    // Learning Helper Functions
    //========================================

    void adjustWeights(double, double);
    void updateLearningRate();
    void updateLearningRateRandomly();

    Expert selectExpert();


    //========================================
    // Cache Management Helper Functions
    //========================================

    bool cacheFull();

    void insertPage(long long int, string,
                    long long int, bool, bool);

    void evictPage();
    void handleMiss(long long int, string);


public:

    // Constructor and Destructor
    CACHEUSCache(int);
    ~CACHEUSCache();

    // Public Cache Functions
    void refer(long long int, string);
    void display();
    void cachehits();
    void refresh();
    void summary();
};

#endif

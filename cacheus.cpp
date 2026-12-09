// Annabelle Marie Lozano
// CACHEUS Cache Implementation

#include "cacheus.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cmath>


//========================================
// Constructor
//========================================

CACHEUSCache::CACHEUSCache(int csize)
{
    // Initialize cache configuration
    this->csize = std::max(0, csize);
    currentTime = 0;


    //========================================
    // Initialize SR-LRU
    //========================================

    if (this->csize > 0)
    {
        qLimit = std::max(1,
            static_cast<int>(
                std::round(this->csize * 0.01)));

        sLimit = this->csize - qLimit;
    }
    else
    {
        qLimit = 0;
        sLimit = 0;
    }

    demotedCount = 0;
    newHistoryCount = 0;


    //========================================
    // Initialize Eviction Histories
    //========================================

    historySize = this->csize / 2;


    //========================================
    // Initialize Adaptive Learning
    //========================================

    weightLRU = 0.5;
    weightLFU = 0.5;

    if (this->csize > 0)
    {
        initialLearningRate = std::sqrt(
            (2.0 * std::log(2.0)) / this->csize);
    }
    else
    {
        initialLearningRate = 0.0;
    }

    learningRate = initialLearningRate;
    currentLearningRate = initialLearningRate;
    previousLearningRate = 0.0;

    previousHitRate = 0.0;
    previousHitRateDifference = 0.0;

    learningPeriod = std::max(1, this->csize);
    periodHits = 0;

    zeroHitRateCount = 0;
    negativeHitRateCount = 0;


    //========================================
    // Initialize Random Number Generator
    //========================================

    randomGenerator.seed(42);

    randomDistribution =
        uniform_real_distribution<double>(0.0, 1.0);


    //========================================
    // Initialize Performance Statistics
    //========================================

    calls = 0;
    total_calls = 0;

    hits = 0;
    total_hits = 0;

    readHits = 0;
    writeHits = 0;
    evictedDirtyPage = 0;

    migration = 0;
    total_migration = 0;


    //========================================
    // Initialize CACHEUS Statistics
    //========================================

    lruEvictions = 0;
    lfuEvictions = 0;
    agreedEvictions = 0;

    lruHistoryHits = 0;
    lfuHistoryHits = 0;

    learningRateUpdates = 0;


    //========================================
    // Display Cache Configuration
    //========================================

    cout << "CACHEUS Algorithm is used" << endl;
    cout << "Cache size is: "
         << this->csize << endl;
}


//========================================
// Destructor
//========================================

CACHEUSCache::~CACHEUSCache()
{
    // Clear shared resident cache
    residentPages.clear();


    // Clear SR-LRU data structures
    SMap.clear();
    QMap.clear();

    S.clear();
    Q.clear();


    // Clear CR-LFU data structures
    frequencySet.clear();


    // Clear SR-LRU eviction history
    lruHistoryMap.clear();
    lruHistoryData.clear();
    lruHistory.clear();


    // Clear CR-LFU eviction history
    lfuHistoryMap.clear();
    lfuHistoryData.clear();
    lfuHistory.clear();
}

//========================================
// SR-LRU Helper Functions
//========================================

// Remove a page from the S list
void CACHEUSCache::removeFromS(long long int x)
{
    auto it = SMap.find(x);

    if (it != SMap.end())
    {
        S.erase(it->second);
        SMap.erase(it);
    }
}

// Remove a page from the Q list
void CACHEUSCache::removeFromQ(long long int x)
{
    auto it = QMap.find(x);

    if (it != QMap.end())
    {
        Q.erase(it->second);
        QMap.erase(it);
    }
}

// Move a resident page to the MRU position of S
void CACHEUSCache::moveToS(long long int x)
{
    auto it = residentPages.find(x);

    // Page must exist in the resident cache
    if (it == residentPages.end())
        return;

    // Remove the page from its previous position
    removeFromS(x);
    removeFromQ(x);

    // Insert at the MRU position of S
    S.push_front(x);
    SMap[x] = S.begin();

    // Update resident page metadata
    it->second.inS = true;
}

// Move a resident page to the MRU position of Q
void CACHEUSCache::moveToQ(long long int x)
{
    auto it = residentPages.find(x);

    // Page must exist in the resident cache
    if (it == residentPages.end())
        return;

    // Remove the page from its previous position
    removeFromS(x);
    removeFromQ(x);

    // Insert at the MRU position of Q
    Q.push_front(x);
    QMap[x] = Q.begin();

    // Update resident page metadata
    it->second.inS = false;
}


// Demote the LRU page from S into Q
void CACHEUSCache::demotePage()
{
    // Nothing to demote
    if (S.empty())
        return;

    // Select the least recently used page in S
    long long int victim = S.back();

    // Access the resident page metadata
    CacheEntry& entry = residentPages.at(victim);

    // Mark the page as demoted
    if (!entry.isDemoted)
    {
        entry.isDemoted = true;
        demotedCount++;
    }

    // Move the page from S into Q
    moveToQ(victim);
}


// Enforce the S partition threshold
void CACHEUSCache::limitStack()
{
    while (!S.empty() &&
           static_cast<int>(S.size()) >= sLimit)
    {
        demotePage();
    }
}

// Adapt the target sizes of S and Q
void CACHEUSCache::adjustSize(bool increaseQ)
{
    if (csize <= 1)
        return;

    if (increaseQ)
    {
        int delta = std::max(1,
            static_cast<int>(std::round(
                static_cast<double>(demotedCount) /
                std::max(1, newHistoryCount))));

        qLimit = std::min(csize - 1,
                          qLimit + delta);

        sLimit = csize - qLimit;
    }
    else
    {
        int delta = std::max(1,
            static_cast<int>(std::round(
                static_cast<double>(newHistoryCount) /
                std::max(1, demotedCount))));

        sLimit = std::min(csize - 1,
                          sLimit + delta);

        qLimit = csize - sLimit;
    }
}

// Handle a resident hit in S
void CACHEUSCache::hitInS(long long int x)
{
    // Move the accessed page to the MRU position
    moveToS(x);
}

// Handle a resident hit in Q
void CACHEUSCache::hitInQ(long long int x)
{
    auto it = residentPages.find(x);

    if (it == residentPages.end())
        return;

    CacheEntry& entry = it->second;

    // Adapt the partition after a demoted-page hit
    if (entry.isDemoted)
    {
        adjustSize(false);

        entry.isDemoted = false;

        if (demotedCount > 0)
            demotedCount--;
    }

    // Remove the page from Q
    removeFromQ(x);

    // Handle a capacity-one cache safely
    if (sLimit <= 0)
    {
        moveToQ(x);
        return;
    }

    // Make room in S before promotion
    if (static_cast<int>(S.size()) >= sLimit)
    {
        demotePage();
    }

    // Promote the requested page into S
    moveToS(x);
}

//========================================
// CR-LFU Helper Functions
//========================================

// Insert a resident page into the frequency set
void CACHEUSCache::insertFrequency(long long int x)
{
    auto it = residentPages.find(x);

    // Verify that the page is resident
    if (it == residentPages.end())
        return;

    const CacheEntry& entry = it->second;

    // Create the frequency entry
    FrequencyEntry frequencyEntry;

    frequencyEntry.page = x;
    frequencyEntry.frequency = entry.frequency;
    frequencyEntry.lastAccess = entry.lastAccess;

    // Insert into the ordered frequency set
    frequencySet.insert(frequencyEntry);
}


// Remove a resident page from the frequency set
void CACHEUSCache::removeFrequency(long long int x)
{
    auto it = residentPages.find(x);

    // Verify that the page is resident
    if (it == residentPages.end())
        return;

    const CacheEntry& entry = it->second;

    // Reconstruct the existing frequency entry
    FrequencyEntry frequencyEntry;

    frequencyEntry.page = x;
    frequencyEntry.frequency = entry.frequency;
    frequencyEntry.lastAccess = entry.lastAccess;

    // Remove the matching entry
    frequencySet.erase(frequencyEntry);
}


// Update the frequency and timestamp of a page
void CACHEUSCache::updateFrequency(long long int x)
{
    auto it = residentPages.find(x);

    // Verify that the page is resident
    if (it == residentPages.end())
        return;

    // Remove the old frequency entry
    removeFrequency(x);

    // Update resident page metadata
    it->second.frequency++;
    it->second.lastAccess = currentTime;

    // Insert the updated frequency entry
    insertFrequency(x);
}


// Return the SR-LRU eviction candidate
long long int CACHEUSCache::getLRUVictim()
{
    // Prefer the least recently used page in Q
    if (!Q.empty())
    {
        return Q.back();
    }

    // Defensive fallback if Q is empty
    if (!S.empty())
    {
        return S.back();
    }

    // No resident page available
    return -1;
}


// Return the CR-LFU eviction candidate
long long int CACHEUSCache::getLFUVictim()
{
    // Verify that a candidate exists
    if (frequencySet.empty())
        return -1;

    // Return the lowest-frequency page
    // using MRU tie-breaking
    return frequencySet.begin()->page;
}


//========================================
// Eviction History Helper Functions
//========================================

// Remove a page from an expert's history
void CACHEUSCache::removeFromHistory(
    long long int x, Expert expert)
{
    if (expert == SR_LRU)
    {
        auto it = lruHistoryMap.find(x);

        if (it != lruHistoryMap.end())
        {
            auto data = lruHistoryData.find(x);

            // Maintain the new history counter
            if (data != lruHistoryData.end())
            {
                if (data->second.isNew &&
                    newHistoryCount > 0)
                {
                    newHistoryCount--;
                }
            }

            // Remove history information
            lruHistory.erase(it->second);
            lruHistoryMap.erase(it);
            lruHistoryData.erase(x);
        }
    }
    else if (expert == CR_LFU)
    {
        auto it = lfuHistoryMap.find(x);

        if (it != lfuHistoryMap.end())
        {
            // Remove history information
            lfuHistory.erase(it->second);
            lfuHistoryMap.erase(it);
            lfuHistoryData.erase(x);
        }
    }
}


// Add an evicted page to an expert's history
void CACHEUSCache::addToHistory(
    long long int x,
    Expert expert,
    const CacheEntry& entry)
{
    // No expert-specific penalty when both agree
    if (expert == BOTH)
        return;

    // Handle zero-length histories
    if (historySize <= 0)
        return;

    // Prevent duplicate history entries
    removeFromHistory(x, SR_LRU);
    removeFromHistory(x, CR_LFU);

    // Preserve evicted page metadata
    HistoryEntry historyEntry;

    historyEntry.frequency = entry.frequency;
    historyEntry.evictionTime = currentTime;
    historyEntry.isNew = entry.isNew;

    if (expert == SR_LRU)
    {
        // Remove oldest history entries if necessary
        while (static_cast<int>(lruHistory.size())
               >= historySize)
        {
            long long int oldest = lruHistory.back();

            removeFromHistory(oldest, SR_LRU);
        }

        // Insert at the front of the history
        lruHistory.push_front(x);
        lruHistoryMap[x] = lruHistory.begin();
        lruHistoryData[x] = historyEntry;

        // Track newly admitted pages
        if (historyEntry.isNew)
        {
            newHistoryCount++;
        }
    }
    else if (expert == CR_LFU)
    {
        // Remove oldest history entries if necessary
        while (static_cast<int>(lfuHistory.size())
               >= historySize)
        {
            long long int oldest = lfuHistory.back();

            removeFromHistory(oldest, CR_LFU);
        }

        // Insert at the front of the history
        lfuHistory.push_front(x);
        lfuHistoryMap[x] = lfuHistory.begin();
        lfuHistoryData[x] = historyEntry;
    }
}


// Handle a miss found in the SR-LRU history
void CACHEUSCache::hitInLRUHistory(
    long long int x, string rwtype)
{
    auto it = lruHistoryData.find(x);

    if (it == lruHistoryData.end())
        return;

    // Preserve metadata before removing history
    HistoryEntry entry = it->second;

    // Record the history hit
    lruHistoryHits++;

    // Remove the historical entry
    removeFromHistory(x, SR_LRU);

    // Adjust partition sizes if the page was new
    if (entry.isNew)
    {
        adjustSize(true);
    }

    // Penalize the SR-LRU expert
    adjustWeights(-1.0, 0.0);

    // Make room for the requested page
    if (cacheFull())
    {
        evictPage();
    }

    // Restore the page into S
    insertPage(x, rwtype,
               entry.frequency, true, false);

    // Enforce the S partition limit
    limitStack();
}


// Handle a miss found in the CR-LFU history
void CACHEUSCache::hitInLFUHistory(
    long long int x, string rwtype)
{
    auto it = lfuHistoryData.find(x);

    if (it == lfuHistoryData.end())
        return;

    // Preserve metadata before removing history
    HistoryEntry entry = it->second;

    // Record the history hit
    lfuHistoryHits++;

    // Remove the historical entry
    removeFromHistory(x, CR_LFU);

    // Penalize the CR-LFU expert
    adjustWeights(0.0, -1.0);

    // Make room for the requested page
    if (cacheFull())
    {
        evictPage();
    }

    // Restore the page into S
    insertPage(x, rwtype,
               entry.frequency, true, false);

    // Enforce the S partition limit
    limitStack();
}


//========================================
// Adaptive Learning Helper Functions
//========================================

// Adjust expert weights using rewards
void CACHEUSCache::adjustWeights(
    double rewardLRU, double rewardLFU)
{
    // Apply multiplicative weight updates
    weightLRU *= std::exp(
        learningRate * rewardLRU);

    weightLFU *= std::exp(
        learningRate * rewardLFU);


    // Calculate normalization factor
    double totalWeight = weightLRU + weightLFU;


    // Normalize the expert weights
    weightLRU /= totalWeight;
    weightLFU /= totalWeight;


    // Prevent either expert from dominating
    // completely
    if (weightLRU >= 0.99)
    {
        weightLRU = 0.99;
        weightLFU = 0.01;
    }
    else if (weightLFU >= 0.99)
    {
        weightLRU = 0.01;
        weightLFU = 0.99;
    }
}

// Select an eviction expert using its weight
CACHEUSCache::Expert CACHEUSCache::selectExpert()
{
    // Generate a random number between 0 and 1
    double randomValue =
        randomDistribution(randomGenerator);


    // Select SR-LRU according to its weight
    if (randomValue < weightLRU)
    {
        return SR_LRU;
    }


    // Otherwise, select CR-LFU
    return CR_LFU;
}

// Adjust the learning rate in a random direction
void CACHEUSCache::updateLearningRateRandomly()
{
    // Correct the learning rate from its
    // upper extreme
    if (learningRate >= 1.0)
    {
        learningRate = 0.9;
    }

    // Correct the learning rate from its
    // lower extreme
    else if (learningRate <= 0.001)
    {
        learningRate = 0.005;
    }

    // Randomly increase the learning rate
    else if (randomDistribution(randomGenerator) < 0.5)
    {
        learningRate = std::min(
            learningRate * 1.25, 1.0);
    }

    // Randomly decrease the learning rate
    else
    {
        learningRate = std::max(
            learningRate * 0.75, 0.001);
    }
}


// Adapt the learning rate based on cache performance
void CACHEUSCache::updateLearningRate()
{
    // Do not evaluate an invalid cache or period
    if (csize <= 0 || learningPeriod <= 0)
        return;

    // Evaluate only at the end of a learning period
    if (currentTime == 0 ||
        currentTime % learningPeriod != 0)
    {
        return;
    }


    //========================================
    // Calculate Current Hit Rate
    //========================================

    double currentHitRate =
        static_cast<double>(periodHits) /
        learningPeriod;

    // Round to three decimal places
    currentHitRate =
        std::round(currentHitRate * 1000.0) /
        1000.0;


    //========================================
    // Calculate Changes in Performance
    //========================================

    double hitRateDifference =
        std::round(
            (currentHitRate - previousHitRate)
            * 1000.0) / 1000.0;

    double learningRateDifference =
        (std::round(currentLearningRate * 1000.0)
         / 1000.0)
        -
        (std::round(previousLearningRate * 1000.0)
         / 1000.0);


    //========================================
    // Determine Adjustment Direction
    //========================================

    double direction =
        learningRateDifference * hitRateDifference;


    //========================================
    // Increase Learning Rate
    //========================================

    if (direction > 0.0)
    {
        learningRate = std::min(
            learningRate +
            std::abs(
                learningRate * learningRateDifference),
            1.0);

        negativeHitRateCount = 0;
        zeroHitRateCount = 0;
    }


    //========================================
    // Decrease Learning Rate
    //========================================

    else if (direction < 0.0)
    {
        learningRate = std::max(
            learningRate -
            std::abs(
                learningRate * learningRateDifference),
            0.001);

        negativeHitRateCount = 0;
        zeroHitRateCount = 0;
    }


    //========================================
    // Handle Stagnating or Declining Performance
    //========================================

    else if (direction == 0.0 &&
             hitRateDifference <= 0.0)
    {
        // No hits and no improvement
        if (currentHitRate <= 0.0 &&
            hitRateDifference == 0.0)
        {
            zeroHitRateCount++;
        }

        // Declining hit rate
        if (hitRateDifference < 0.0)
        {
            negativeHitRateCount++;
            zeroHitRateCount++;
        }

        // Reset after repeated poor performance
        if (zeroHitRateCount >= 10)
        {
            learningRate = std::min(
                std::max(initialLearningRate, 0.001),
                1.0);

            zeroHitRateCount = 0;
        }

        else if (hitRateDifference < 0.0)
        {
            if (negativeHitRateCount >= 10)
            {
                learningRate = std::min(
                    std::max(initialLearningRate, 0.001),
                    1.0);

                negativeHitRateCount = 0;
            }

            else
            {
                updateLearningRateRandomly();
            }
        }
    }


    //========================================
    // Save Learning Period Information
    //========================================

    previousLearningRate = currentLearningRate;
    currentLearningRate = learningRate;

    previousHitRate = currentHitRate;
    previousHitRateDifference = hitRateDifference;

    // Reset hit counter for the next period
    periodHits = 0;

    // Record completed learning-rate evaluation
    learningRateUpdates++;
}


//========================================
// Cache Management Helper Functions
//========================================

// Determine whether the resident cache is full
bool CACHEUSCache::cacheFull()
{
    return residentPages.size() >=
           static_cast<size_t>(csize);
}


// Insert a page into the shared resident cache
void CACHEUSCache::insertPage(
    long long int x,
    string rwtype,
    long long int frequency,
    bool insertIntoS,
    bool isNew)
{
    // Prevent invalid or duplicate insertions
    if (csize <= 0 || cacheFull())
        return;

    if (residentPages.find(x) != residentPages.end())
        return;


    //========================================
    // Initialize Page Metadata
    //========================================

    CacheEntry entry;

    entry.frequency = frequency;
    entry.lastAccess = currentTime;

    entry.inS = insertIntoS;
    entry.isDemoted = false;
    entry.isNew = isNew;

    entry.isDirty = (rwtype == "Write");


    //========================================
    // Insert into Shared Resident Cache
    //========================================

    residentPages[x] = entry;


    //========================================
    // Register with SR-LRU
    //========================================

    if (insertIntoS && sLimit > 0)
    {
        moveToS(x);
    }
    else
    {
        moveToQ(x);
    }


    //========================================
    // Register with CR-LFU
    //========================================

    insertFrequency(x);


    //========================================
    // Update Migration Statistics
    //========================================

    migration++;
    total_migration++;
}


// Evict a page using the CACHEUS learning mechanism
void CACHEUSCache::evictPage()
{
    // Nothing to evict
    if (residentPages.empty())
        return;


    //========================================
    // Obtain Expert Candidates
    //========================================

    long long int lruVictim = getLRUVictim();
    long long int lfuVictim = getLFUVictim();

    long long int victim = -1;

    Expert selectedExpert = selectExpert();


    //========================================
    // Determine Eviction Victim
    //========================================

    // Both experts nominate the same page
    if (lruVictim == lfuVictim)
    {
        victim = lruVictim;
        selectedExpert = BOTH;
    }

    // SR-LRU is selected
    else if (selectedExpert == SR_LRU)
    {
        victim = lruVictim;
    }

    // CR-LFU is selected
    else
    {
        victim = lfuVictim;
    }


    //========================================
    // Retrieve Victim Metadata
    //========================================

    auto it = residentPages.find(victim);

    if (it == residentPages.end())
        return;

    // Preserve metadata before deletion
    CacheEntry entry = it->second;


    //========================================
    // Update Eviction Statistics
    //========================================

    if (selectedExpert == BOTH)
    {
        agreedEvictions++;
    }
    else if (selectedExpert == SR_LRU)
    {
        lruEvictions++;
    }
    else
    {
        lfuEvictions++;
    }


    //========================================
    // Track Dirty Page Evictions
    //========================================

    if (entry.isDirty)
    {
        evictedDirtyPage++;
    }


    //========================================
    // Update Demotion Counter
    //========================================

    if (entry.isDemoted)
    {
        if (demotedCount > 0)
        {
            demotedCount--;
        }

        entry.isDemoted = false;
    }


    //========================================
    // Remove from SR-LRU
    //========================================

    if (entry.inS)
    {
        removeFromS(victim);
    }
    else
    {
        removeFromQ(victim);
    }


    //========================================
    // Remove from CR-LFU
    //========================================

    removeFrequency(victim);


    //========================================
    // Remove from Shared Resident Cache
    //========================================

    residentPages.erase(it);


    //========================================
    // Record Eviction History
    //========================================

    addToHistory(victim, selectedExpert, entry);
}


// Handle an ordinary cache miss
void CACHEUSCache::handleMiss(
    long long int x, string rwtype)
{
    // Do not insert into a zero-capacity cache
    if (csize <= 0)
        return;

    long long int frequency = 1;


    //========================================
    // Case 1: Initial Population of S
    //========================================

    if (static_cast<int>(S.size()) < sLimit &&
        Q.empty() && !cacheFull())
    {
        insertPage(x, rwtype,
                   frequency, true, false);
    }


    //========================================
    // Case 2: Initial Population of Q
    //========================================

    else if (!cacheFull() &&
             static_cast<int>(Q.size()) < qLimit)
    {
        insertPage(x, rwtype,
                   frequency, false, false);
    }


    //========================================
    // Case 3: Ordinary Cache Replacement
    //========================================

    else
    {
        // Make room if the cache is full
        if (cacheFull())
        {
            evictPage();
        }

        // Admit the new page into Q
        insertPage(x, rwtype,
                   frequency, false, true);

        // Enforce the S partition threshold
        limitStack();
    }
}


//========================================
// Main Cache Reference Function
//========================================

void CACHEUSCache::refer(
    long long int x, string rwtype)
{
    //========================================
    // Update Request Statistics
    //========================================

    calls++;
    total_calls++;
    currentTime++;

    // Handle zero-capacity caches
    if (csize <= 0)
        return;


    //========================================
    // Evaluate Adaptive Learning Rate
    //========================================

    updateLearningRate();


    //========================================
    // Case 1: Resident Cache Hit
    //========================================

    auto it = residentPages.find(x);

    if (it != residentPages.end())
    {
        // Update hit statistics
        hits++;
        total_hits++;
        periodHits++;


        // Track read and write hits
        if (rwtype == "Read")
        {
            readHits++;
        }
        else
        {
            writeHits++;

            // Mark the page as dirty
            it->second.isDirty = true;
        }


        // Update CR-LFU frequency information
        updateFrequency(x);


        // Update SR-LRU recency information
        if (it->second.inS)
        {
            hitInS(x);
        }
        else
        {
            hitInQ(x);
        }

        return;
    }


    //========================================
    // Case 2: SR-LRU History Hit
    //========================================

    if (lruHistoryData.find(x) !=
        lruHistoryData.end())
    {
        hitInLRUHistory(x, rwtype);

        return;
    }


    //========================================
    // Case 3: CR-LFU History Hit
    //========================================

    if (lfuHistoryData.find(x) !=
        lfuHistoryData.end())
    {
        hitInLFUHistory(x, rwtype);

        return;
    }


    //========================================
    // Case 4: Ordinary Cache Miss
    //========================================

    handleMiss(x, rwtype);
}


//========================================
// Display Cache Contents
//========================================

void CACHEUSCache::display()
{
    // Display adaptive partition sizes
    cout << "S limit: " << sLimit << endl;
    cout << "Q limit: " << qLimit << endl;


    //========================================
    // Display SR-LRU Resident Lists
    //========================================

    cout << "S (MRU to LRU): ";

    for (auto x : S)
    {
        cout << x << " ";
    }

    cout << endl;


    cout << "Q (MRU to LRU): ";

    for (auto x : Q)
    {
        cout << x << " ";
    }

    cout << endl;


    //========================================
    // Display CR-LFU Frequency Information
    //========================================

    cout << "Frequency Set: ";

    for (const auto& entry : frequencySet)
    {
        cout << "(" << entry.page
             << ", freq=" << entry.frequency
             << ", time=" << entry.lastAccess
             << ") ";
    }

    cout << endl;


    //========================================
    // Display Eviction Histories
    //========================================

    cout << "SR-LRU History: ";

    for (auto x : lruHistory)
    {
        cout << x << " ";
    }

    cout << endl;


    cout << "CR-LFU History: ";

    for (auto x : lfuHistory)
    {
        cout << x << " ";
    }

    cout << endl;


    //========================================
    // Display Adaptive Learning Information
    //========================================

    cout << "SR-LRU Weight: "
         << weightLRU << endl;

    cout << "CR-LFU Weight: "
         << weightLFU << endl;

    cout << "Learning Rate: "
         << learningRate << endl;

    cout << "Demoted Pages: "
         << demotedCount << endl;

    cout << "New History Pages: "
         << newHistoryCount << endl;

    cout << "Resident Pages: "
         << residentPages.size()
         << "/" << csize << endl;
}


//========================================
// Report Cache Performance
//========================================

void CACHEUSCache::cachehits()
{
    // Calculate performance ratios
    double hitRatio = 0.0;
    double readHitRatio = 0.0;
    double writeHitRatio = 0.0;

    if (calls > 0)
    {
        hitRatio =
            static_cast<double>(hits) / calls;

        readHitRatio =
            static_cast<double>(readHits) / calls;

        writeHitRatio =
            static_cast<double>(writeHits) / calls;
    }


    //========================================
    // Display Standard Performance Statistics
    //========================================

    cout << "calls: " << calls
         << ", hits: " << hits
         << ", readHits: " << readHits
         << ", writeHits: " << writeHits
         << ", evictedDirtyPage: "
         << evictedDirtyPage << endl;


    //========================================
    // Display CACHEUS-Specific Statistics
    //========================================

    cout << "SR-LRU Evictions: "
         << lruEvictions << endl;

    cout << "CR-LFU Evictions: "
         << lfuEvictions << endl;

    cout << "Agreed Evictions: "
         << agreedEvictions << endl;

    cout << "SR-LRU History Hits: "
         << lruHistoryHits << endl;

    cout << "CR-LFU History Hits: "
         << lfuHistoryHits << endl;

    cout << "Final SR-LRU Weight: "
         << weightLRU << endl;

    cout << "Final CR-LFU Weight: "
         << weightLFU << endl;

    cout << "Final Learning Rate: "
         << learningRate << endl;

    cout << "Learning Rate Evaluations: "
         << learningRateUpdates << endl;


    //========================================
    // Save Experimental Results
    //========================================

    ofstream result(
        "ExperimentalResult.txt",
        ios_base::app);

    if (result.is_open())
    {
        result << "CACHEUS "
               << "CacheSize " << csize
               << " calls " << calls
               << " hits " << hits
               << " hitRatio " << hitRatio
               << " readHits " << readHits
               << " readHitRatio " << readHitRatio
               << " writeHits " << writeHits
               << " writeHitRatio " << writeHitRatio
               << " evictedDirtyPage "
               << evictedDirtyPage
               << "\n";
    }

    result.close();
}

//========================================
// Reset Interval Statistics
//========================================

void CACHEUSCache::refresh()
{
    // Reset current request statistics
    calls = 0;
    hits = 0;

    readHits = 0;
    writeHits = 0;

    evictedDirtyPage = 0;

    migration = 0;
}


//========================================
// Display Cumulative Cache Summary
//========================================

void CACHEUSCache::summary()
{
    cout << "CACHEUS Algorithm Summary"
         << endl;


    //========================================
    // Display Cumulative Performance
    //========================================

    cout << "Total cache calls: "
         << total_calls << endl;

    cout << "Total cache hits: "
         << total_hits << endl;

    cout << "Total migrations: "
         << total_migration << endl;


    // Calculate cumulative hit ratio
    double totalHitRatio = 0.0;

    if (total_calls > 0)
    {
        totalHitRatio =
            static_cast<double>(total_hits) /
            total_calls;
    }

    cout << "Total hit ratio: "
         << totalHitRatio << endl;


    //========================================
    // Display Cumulative Expert Statistics
    //========================================

    cout << "Total SR-LRU evictions: "
         << lruEvictions << endl;

    cout << "Total CR-LFU evictions: "
         << lfuEvictions << endl;

    cout << "Total agreed evictions: "
         << agreedEvictions << endl;

    cout << "Total SR-LRU history hits: "
         << lruHistoryHits << endl;

    cout << "Total CR-LFU history hits: "
         << lfuHistoryHits << endl;


    //========================================
    // Display Final Adaptive Learning State
    //========================================

    cout << "Final SR-LRU weight: "
         << weightLRU << endl;

    cout << "Final CR-LFU weight: "
         << weightLFU << endl;

    cout << "Final learning rate: "
         << learningRate << endl;

    cout << "Total learning rate evaluations: "
         << learningRateUpdates << endl;

    cout << "Final S limit: "
         << sLimit << endl;

    cout << "Final Q limit: "
         << qLimit << endl;
}

/* vowel_counting_original.c */
/* 214007346 Yahali Mashiach */

#include <stdbool.h>
#include <stdio.h>

#define LOOP_UNROLL_FACTOR 4

// Simple, unoptimized vowel counting
// This is the baseline implementation

// Count array for each character
int letterCounts[26];  // a-z counts
int digitCounts[10];   // 0-9 counts
const char* piDigits = "3141592653589793238462643383279502884197169399375105820974944592307816406286208998628034825342117067";

int isLowerVowel(char c) {
    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
}

int isUpperVowel(char c) {
    return (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U');
}

int isVowel(char c) {
    return isLowerVowel(c) || isUpperVowel(c);
}

int isLowerLetter(char c) {
    return (c >= 'a' && c <= 'z');
}

int isUpperLetter(char c) {
    return (c >= 'A' && c <= 'Z');
}

int isDigit(char c) {
    return (c >= '0' && c <= '9');
}

void countCharacter(char c) {
    // check for digits by a simple range check
    if (c >= '0' && c <= '9') {
        digitCounts[c - '0']++;

        return;
    } 

    // check for lowercase letters by a simple range check
    if (c >= 'a' && c <= 'z') {
        letterCounts[c - 'a']++;

        return;
    } 

    // check for uppercase letters by a simple range check
    if (c >= 'A' && c <= 'Z') {
        letterCounts[c - 'A']++;
    }
}


// function to find longest string that matches pi digits
int findLongestPiMatch(char* buf, int size) {
    const int piLength = 100;
    int longestMatch = 0;

    for (register int i = 0; i < size; i++) {
        if (buf[i] != '3') 
            continue;
        int limit = size - i;
        if (limit > piLength) 
            limit = piLength;

        int cur = 1;
        for (register int j = 1; j < limit; j++) {
            // break early as soon as we find a mismatch
            if (buf[i + j] != piDigits[j]) 
                break;
            cur++;
        }

        if (cur > longestMatch) longestMatch = cur;
    }

    return longestMatch;
}

// Find the position with highest Hamming match to 100 digits of pi
// Hamming match = count of positions where characters match (ignores mismatches in between)
void findBestHammingMatch(char* buf, int size) {
    register int piLength = 100;
    register int bestIndex = -1;
    register int bestHammingScore = 0;
    register int i = 0;
    
    // Check every possible starting position in buffer
    for (; i <= size - piLength; i++) {
        register int hammingScore = 0;
        register int char0 = 0;
        register int char1 = 0; 
        register int char2 = 0; 
        register int  char3 = 0;
        register int j = 0;
        const char* p = buf + i;

        // add loop unrolling to check 4 characters at a time
        for (; j + 3 < piLength; j += LOOP_UNROLL_FACTOR) {
            if (p[j] == piDigits[j])
                 char0++;
            if (p[j + 1] == piDigits[j + 1]) 
                char1++;
            if (p[j + 2] == piDigits[j + 2]) 
                char2++;
            if (p[j + 3] == piDigits[j + 3]) 
                char3++;
        }

        // Add the counts from the unrolled loop
        for (; j < piLength; j++) {
            if (p[j] == piDigits[j]) {
                char0++;
            }
        }
        
        hammingScore = char0 + char1 + char2 + char3;
        // Track the best match
        if (hammingScore > bestHammingScore) {
            bestHammingScore = hammingScore;
            bestIndex = i;
        }
    }
    
    // Print results
    printf("=== Best Hamming Match to Pi (100 digits) ===\n");
    printf("Best index: %d\n", bestIndex);
    printf("Hamming score: %d/100 matches\n", bestHammingScore);
    
    if (bestIndex >= 0) {
        // Print character-by-character comparison
        printf("Character-by-character comparison:\n");
        printf("Pi:  ");

        register int j = 0;
        for (; j < piLength; j++) {
            printf("%c", piDigits[j]);
        }
        printf("\n");
        
        printf("Buf: ");
        register int i = 0;
        for (; i < piLength; i++) {
            printf("%c", buf[bestIndex + i]);
        }
        printf("\n");
        
        printf("     ");
        register int x = 0;

        for (; x < piLength; x++) {
            printf("%c", (buf[bestIndex + x] == piDigits[x]) ? '^' : ' ');
        }
        printf("\n");
    }
}

// Counts characters at addresses divisible by 1000 (huge stride = cache miss every access)
void analyzeAtSparseAddresses(char* buf, int size) {
    int count3 = 0;        // How many times '3' appears at index % 1000 == 0
    int vowelCount = 0;    // Vowels at those positions
    int digitCount = 0;    // Digits at those positions
    int positionsChecked = 0;
    
    // Jump by 1000 each time - this is TERRIBLE for cache!
    // Each access is ~1000 bytes apart, far exceeding cache line size (64 bytes)
    // Every single access will likely be a cache miss
    for (int i = 0; i < size; i += 1000) {
        char c = buf[i];
        positionsChecked++;
        
        // Count '3' at these sparse positions
        if (c == '3') {
            count3++;
        }
        
        // Also count vowels and digits for comparison
        if ((c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') || (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U')) {
            vowelCount++;
        }
        if (isDigit(c)) {
            digitCount++;
        }
    }
    
    printf("Positions checked: %d\n", positionsChecked);
    printf("Count of '3' at addresses divisible by 1000: %d\n", count3);
    printf("Vowels at sparse addresses: %d\n", vowelCount);
    printf("Digits at sparse addresses: %d\n", digitCount);
}

int countVowels(char* buf, int size) {
    // Reset counts
    for (int i = 0; i < 26; i++) {
        letterCounts[i] = 0;
    }
    for (int i = 0; i < 10; i++) {
        digitCounts[i] = 0;
    }
    
    int vowelCount = 0;
    
    // pi digits check - find longest matching substring
    int longestPiMatch = findLongestPiMatch(buf, size);
    printf("Longest pi digit match found: %d characters\n", longestPiMatch);
    
    // Find best Hamming match to pi digits
    findBestHammingMatch(buf, size);
    
    // analysis - counts '3' at sparse addresses
    analyzeAtSparseAddresses(buf, size);
    
    for (int i = 0; i < size; i++) {
        char c = buf[i];
        
        // Count this character
        countCharacter(c);
        
        // Check if vowel
        if (isVowel(c)) {
            vowelCount++;
        }
    }
    
    return vowelCount;
}

// Getter functions for statistics

int* getLetterCounts() {
    return letterCounts;
}

int* getDigitCounts() {
    return digitCounts;
}

void printAllStats(int vowelCount) {
    printf("Vowel count: %d, Letters: [", vowelCount);
    
    register bool first = true;
    register int i = 0;
    for (; i < 26; i++) {
        if (letterCounts[i] > 0) {
            if (!first) 
            printf(", ");
            printf("(%c,%d)", 'a' + i, letterCounts[i]);
            first = false;
        }
    }
    
    printf("], Digits: [");
    first = true;
    i = 0;
    for (; i < 10; i++) {
        if (digitCounts[i] > 0) {
            if (!first) 
                printf(", ");

            printf("(%d,%d)", i, digitCounts[i]);
            first = false;
        }
    }
    printf("]\n");
}

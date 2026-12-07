/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

#define TAG(k) ((uint32_t)((k) << 20))

static  int find_b(void){
    int b = 0;

    cache_flush();
    cache_load(0);

    while (b < 31 && cache_load((uint32_t)1 << b)){
        b++;
    }
    return b;
}

static int find_E(void) 
{ 
    int k, i; 

    for (k = 0; k <= 16; k++) { 
        int miss = 0; 


        cache_flush(); 
        for (i = 0; i <= k; i++) 
            cache_load(TAG(i)); 
        for (i = 0; i <= k; i++) 
            if (!cache_load(TAG(i))) 
                miss = 1; 
        if (miss) 
            return k; 
    } 
    return 0; 
} 

static int find_s(int b, int E) 
{ 
    int cand, i; 

    for (cand = 1; cand <= 9; cand++) { 
        uint32_t stride = (uint32_t)1 << (b + cand); 
        int collision = 0; 
        cache_flush(); 
        for (i = 0; i <= E; i++) 
            cache_load((uint32_t)i * stride); 
        for (i = 0; i <= E; i++) 
            if (!cache_load((uint32_t)i * stride)) 
                collision = 1; 
        if (collision) 
            return cand; 
    } 
    return 0; 
} 

static int find_wa(void) 
{ 
    cache_flush(); 
    cache_store(0); 
    return cache_load(0) ? 1 : 0; 
} 

static int find_policy(int E){
    int hits = 0,miss = 0;

    if (E <= 1){
        return POLICY_LRU;
    }

    for (int i = 0;i < 256;i++){
        cache_flush();
        for (int k = 0;k < E;k++){
            cache_load(TAG(k));
        }
        cache_load(TAG(0));
        cache_load(TAG(E));
        
        if(cache_load(TAG(0))){
            hits++;
        }
        else{
            miss++;
        }
    }

    if (hits && miss){
        return POLICY_RANDOM;
    }
    else if (hits){
        return POLICY_LRU;
    }
    return  POLICY_FIFO;
}



void solve(void)
{
    cache_flush();
    int b = find_b(); 
    int E = find_E(); 
    int s = find_s(b, E); 
    int wa = find_wa(); 
    int policy = find_policy(E); 
 
    report(b, s, E, policy, wa); 
}

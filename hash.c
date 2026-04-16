#include <stdio.h>
#include <string.h>
#include "inc/bTypes.h"
//#include "inc/const.h"

static u32 hashConst[] = { // must be non-zero
    0x67e6096a,
    0x85ae67bb,
    0x72f36e3c,
    0x3af54fa5,
    0x7f520e51,
    0x8c68059b,
    0xabd9831f,
    0x19cde05b,

    /*
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
    */
};

#define HASH_LEN 32 /* byte */

#define choose(x, y, z) ((x & y) ^ ((~x) & z))
#define rotation32(x, n) ((x >> n) | (x << (32 - n)))
#define rotation64(x, n) ((x >> n) | (x << (64 - n)))
#define majority(x, y, z) ((x & y) ^ (x & z) ^ (y & z))
#define hashVar(x, digest) hashCust(&x, sizeof(x), digest)


static INLINE u32 rotationA(u32 input){
    u32 t1 = rotation32(input, 7);
    u32 t2 = rotation32(input, 18);
    u32 t3 = input >> 3;
    return (t1 ^ t2) ^ t3;
}

static INLINE u32 rotationB(u32 input){
    u32 t1 = rotation32(input, 17);
    u32 t2 = rotation32(input, 19);
    u32 t3 = input >> 10;
    return (t1 ^ t2) ^ t3;
}

static INLINE u32 rotationC(u32 input){
    u32 t1 = rotation32(input, 2);
    u32 t2 = rotation32(input, 13);
    u32 t3 = rotation32(input, 22);
    return (t1 ^ t2) ^ t3;
}

static INLINE u32 rotationD(u32 input){
    u32 t1 = rotation32(input, 6);
    u32 t2 = rotation32(input, 11);
    u32 t3 = rotation32(input, 25);
    return (t1 ^ t2) ^ t3;
}

static void updataHash_cust(u32 input[16], byte digest[HASH_LEN]){
    u32* reg = (u32*)digest;
    //u32* cuberoot = (u32*)&hashConst[8];
    u32 schedule[64] = {0};
    memcpy(schedule, input, sizeof(input));
    for(int i = 16; i < 64; i++){
        u64 temp = 0;
        temp = schedule[i-16] + rotationA(schedule[i-15]);
        temp = temp + schedule[i-7];
        temp = temp + rotationB(schedule[i-2]);
        schedule[i] = (u32)temp;
    }
    for(int i = 0; i < 64; i++){
        u64 t1 = choose(reg[4], reg[5], reg[6]) + rotationD(reg[4]);
        u64 t2 = rotationC(reg[0]) + majority(reg[0], reg[1], reg[2]);
        t1 = t1 + reg[7];
        //t1 = t1 + cuberoot[i];
        t1 = t1 + schedule[i];
        for(int i = 7; i > 0; i--) reg[i] = reg[i-1];
        reg[0] = t1 + t2;
        reg[4] = reg[4] + t1;
    }
}


extern void hashCust(void* input, u64 size, byte digest[HASH_LEN]){
    u32 block[16] = {0};
    u64 len = size/sizeof(block);
    memcpy(digest, hashConst, HASH_LEN);
    for(u64 i = 0; i < len; i++){
        u32* temp = (u32*)input;
        updataHash_cust(&temp[i*16], digest);
    }
    for(u64 i = 0; i < size%sizeof(block); i++){
        byte* t1 = (byte*)block;
        byte* t2 = (byte*)input;
        t1[i] = t2[i+(len*64)]; 
    }
    updataHash_cust(block, digest);
}

extern u64 hashBlock(void* input, u64 size){
    u64 digest;
    u64 reg[16];
    u64 len = size/sizeof(reg)+1;
    for(u64 i = 0; i < len; i++){
        u64* temp = (u64*)input;
        memcpy(reg, input, sizeof(reg));
    }
    return digest;
}

#define NUM_ELEM(x) sizeof(x)/sizeof(x[0])
#define LFSR_32(s) ((s>>1) ^ (s>>4) ^ (s>>31))&1
#define LFSR_SET_32(s) s = (LFSR_32(s)) ? (s >> 1) | 0x80000000: s >> 1

extern void initHash(void* seed, u64 size){
    if(size && seed){ //cannot iterate on zero data, it will crash.
        u32* input = (u32*)seed;
        if(size < sizeof(hashConst)){
            u64 len = (size/4)+(size%4 != 0); //dirty unit convertion
            for(u64 i = 0; i < len; i++) hashConst[i] = input[i];
            for(u64 i = len; i < NUM_ELEM(hashConst); i++){
                hashConst[i] = hashConst[i-1];
                for(int ii = 0; ii < 32; ii++) LFSR_SET_32(hashConst[i]);
            }
        } else {
            for(u64 i = 0; i < NUM_ELEM(hashConst); i++) hashConst[i] = input[i];
        }
    }
    hashConst[0] = (~hashConst[0]); //prevent zero as a valid input
}

extern void pHash(byte digest[HASH_LEN]){
    for(int i = 0; i < HASH_LEN; i++) printf("%02x", digest[i]);
    putc(10, stdout);
}

extern void hashStr(char* str, byte out[HASH_LEN]){
    u64 len = 0;
    while(str[len])len++;
    hashCust(str, len, out);
}

/** sorces:
 * https://emn178.github.io/online-tools/sha256.html
 * https://sha256algorithm.com/
 * https://www.youtube.com/watch?v=f9EbD6iY9zI
 *
 */

#ifdef TEST_HASH


int main(int c, char** v){
    putc(10, stdout);
    byte digest[HASH_LEN] = {0};
    for(int i = 1; i < c; i++){
        printf("%s: ", v[i]);
        hashStr(v[i], digest);
        pHash(digest);
    }

    /*
       putc(10, stdout);
       hashStr("abc", digest);
       pHash(digest);
       hashStr("abc", digest);
       pHash(digest);
       hashStr("hello world", digest);
       pHash(digest);
       hashStr("abc", digest);
       pHash(digest);
       hashStr("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa", digest);
       pHash(digest);
       hashStr("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa", digest);
       pHash(digest);
       hashStr("ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad", digest);
       pHash(digest);
       hashStr("", digest);
       pHash(digest);
       u16 num = 0;
       hashVar(num, digest);
       pHash(digest);
       hashStr("abc", digest);
       hashCust(digest, HASH_LEN, digest);
       pHash(digest);
       */

    u16 num = ~0;
    for(u32 i = 0; i < num; i++){
        printf("%d,", i);
        hashVar(i, digest);
        pHash(digest);
    }
    putc(10, stdout);
    return 0;
}

#endif

#ifdef TEST_TIME

#include <time.h>
#include <stdlib.h>

// rough test results:
// none   =   958,373 hash/s
// inline = 1,140,165 hash/s
// O1     = 2,092,599 hash/s
// O2     = 3,974,714 hash/s ... (new)2,552,284
// O3     = 6,998,997 hash/s

int main(int c, char** v){
    u64 t = 0;
    u32 limit = ~0;
    putc(10, stdout);
    byte digest[HASH_LEN] = {0};
    u32 temp, now = time(NULL);
    if(c == 2) limit = now + atoi(v[1]) + 2;
    for(int i = 2; i < c; i++){
        printf("%s: ", v[i]);
        hashStr(v[i], digest);
        pHash(digest);
    }
    while(now < limit){
        if(temp != now){
            printf("%zu hashs per sec\n", t);
            temp = now;
            t = 0;
        }
        now = time(NULL);
        hashVar(t, digest);
        t++;
    }
    putc(10, stdout);
    return 0;
}

#endif


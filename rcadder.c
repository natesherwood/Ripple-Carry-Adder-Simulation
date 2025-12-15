#include <stdbool.h>
#include "rcadder.h"

void bitAdd(BitResult* result, unsigned int bit_a, unsigned int bit_b, unsigned int carry_in, bool subtraction) {
    if (subtraction) {
        result->sum = bit_a ^ bit_b ^ carry_in;
        
        bool not_a = !bit_a;
        bool a_xor_b = bit_a ^ bit_b;
        bool not_a_xor_b = !a_xor_b;
        
        result->carry = (not_a & bit_b) | (carry_in & not_a_xor_b);
    } else {
        result->sum = bit_a ^ bit_b ^ carry_in;
        
        bool a_and_b = bit_a & bit_b;
        bool a_xor_b = bit_a ^ bit_b;
        bool carry_and_xor = carry_in & a_xor_b;
        
        result->carry = a_and_b | carry_and_xor;
    }
}

void rippleCarryAdd(BitResult* results, unsigned int width, unsigned int a, unsigned int b) {
    unsigned int carry = 0;
    unsigned int i = 0;
    
    while (i < width) {
        unsigned int result_index = width;
        result_index--;
        unsigned int j = 0;
        while (j < i) {
            result_index--;
            j++;
        }
        
        unsigned int bit_a = (a >> i) & 1;
        unsigned int bit_b = (b >> i) & 1;
        
        bitAdd(&results[result_index], bit_a, bit_b, carry, false);
        
        carry = results[result_index].carry;
        
        i++;
    }
}

void rippleCarrySubtract(BitResult* results, unsigned int width, unsigned int a, unsigned int b) {
    unsigned int borrow = 0;
    unsigned int i = 0;
    
    while (i < width) {
        unsigned int result_index = width;
        result_index--;
        unsigned int j = 0;
        while (j < i) {
            result_index--;
            j++;
        }
        
        unsigned int bit_a = (a >> i) & 1;
        unsigned int bit_b = (b >> i) & 1;
        
        bitAdd(&results[result_index], bit_a, bit_b, borrow, true);
        
        borrow = results[result_index].carry;
        
        i++;
    }
}

void rippleMultiply(BitResult* results, unsigned int width, unsigned int a, unsigned int b) {
    unsigned int i = 0;
    while (i < width) {
        results[i].sum = 0;
        results[i].carry = 0;
        i++;
    }
    
    unsigned int count = 0;
    while (count < b) {
        unsigned int current = 0;
        unsigned int i = 0;
        
        while (i < width) {
            unsigned int bit_pos = width;
            bit_pos--;
            unsigned int j = 0;
            while (j < i) {
                bit_pos--;
                j++;
            }
            
            if (results[i].sum) {
                current |= (1 << bit_pos);
            }
            i++;
        }
        
        BitResult temp[32];
        rippleCarryAdd(temp, width, current, a);
        
        i = 0;
        while (i < width) {
            results[i].sum = temp[i].sum;
            results[i].carry = temp[i].carry;
            i++;
        }
        
        count++;
    }
}
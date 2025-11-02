/*
    MIT License

    Copyright (c) 2025 Sebastian Miles

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all
    copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
    SOFTWARE.
*/

#include "flint/flint.h"
#include "flint/fq_nmod.h"

using llu = unsigned long long;

llu ipow(llu base, int exp) { // returns 0 on overflow
    if(exp==0) return 1;
    else if(!(exp%2)) return ipow(base*base,exp/2);
    else if(exp==1) return base;
    return base*ipow(base*base,(exp-1)/2);
}

int main() {
    int characteristic = 5;
    int degree = 2;

    llu q = ipow(characteristic, degree);

    fq_nmod_ctx_t ctx; // Context for finite field operation
    fq_nmod_ctx_init_conway_ui(ctx, characteristic, degree, "hello"); // Initialize context for F_{5^3} using Conway polynomial

    // Generator of the field
    fq_nmod_t gen;
    fq_nmod_init(gen, ctx);
    fq_nmod_gen(gen, ctx);
    

    int b = 3;

    // y²=x³+x+B
    int count = 0;
    
    fq_nmod_t B;
    fq_nmod_init(B, ctx);
    fq_nmod_set_ui(B, b, ctx);

    if(fq_nmod_is_square(B, ctx)) {
        count += 2; // If B is a square, add 2 points for x=0
    }

    fq_nmod_t x, rhs; // Elements in the finite field
    fq_nmod_init(x, ctx);
    fq_nmod_one(x, ctx);
    fq_nmod_init(rhs, ctx);
    for (llu i = 0; i < q-1; i++) { // Iterate all elements in F_q
        fq_nmod_pow_ui(rhs, x, 3, ctx); // Compute x³
        fq_nmod_add(rhs, rhs, x, ctx); // Add x
        fq_nmod_add(rhs, rhs, B, ctx); // Add B

        // Check if rhs is a quadratic residue
        if(fq_nmod_is_zero(rhs, ctx)) { // If rhs == 0, one solution
            count+=1;
            fq_nmod_print_pretty(x, ctx);
            flint_printf(": %d\n", i);

        } else if (fq_nmod_is_square(rhs, ctx)) {
            count+=2;
        }
        fq_nmod_mul(x, x, gen, ctx); // Set x-coordinate
    }

    count++; // Account for point at infinity

    printf("Number of points on the curve y²=x³+x+%d over F_{%d^%d}: %d\n", b, characteristic, degree, count);

    fq_nmod_clear(rhs, ctx);
    fq_nmod_clear(x, ctx);
    fq_nmod_clear(B, ctx);
    fq_nmod_ctx_clear(ctx);

    return 0;

}
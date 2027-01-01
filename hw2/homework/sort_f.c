/**
 * Copyright (c) 2012 MIT License by 6.172 Staff
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to
 * deal in the Software without restriction, including without limitation the
 * rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
 * sell copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 **/


#include "./util.h"

// Function prototypes
static void merge_f(data_t* A, int p, int q, int r, data_t* scratch);
static void copy_f(data_t* source, data_t* dest, int n);

// A basic merge sort routine that sorts the subarray A[p..r]

void sort_f_rec(data_t* A, int p, int r, data_t* scratch) {
  assert(A);
  if (p < r) {
    int q = (p + r) / 2;
    sort_f_rec(A, p, q, scratch);
    sort_f_rec(A, q + 1, r, scratch);
    merge_f(A, p, q, r, scratch);
  }
}

void sort_f(data_t* A, int p, int r) {
  assert(A);
  if(p>r) return;

  int n = r - p + 1;
  data_t* scratch = 0;
  mem_alloc(&scratch, n/2+2);

  if(scratch == NULL) return;
  sort_f_rec(A, p, r, scratch);
  mem_free(&scratch);
}
// A merge routine. Merges the sub-arrays A [p..q] and A [q + 1..r].
// Uses two arrays 'left' and 'right' in the merge operation.
static void merge_f(data_t* A, int p, int q, int r, data_t* scratch) {
  assert(A);
  assert(p <= q);
  assert((q + 1) <= r);
  int n1 = q - p + 1;
  // int n2 = r - q;
  data_t* left = scratch;
  // mem_alloc(&right, n2 + 1);
  if (left == NULL/* || right == NULL*/) {
    // mem_free(&left);
    // mem_free(&right);
    return;
  }

  copy_f((A+p), left, n1);
  // copy_f((A+q+1), right, n2);
  left[n1]= UINT_MAX;
  // right[n2] = UINT_fAX;

  data_t* kpt=A+p;
  data_t* ipt=left;
  data_t* jpt=A+q+1;
  data_t* jend = A+r+1;
  // int i = 0;
  // int j = 0;

  for (int k = p; k <= r; k++) {
    if (jpt == jend || *ipt <= *jpt) {
      *kpt = *ipt;
      ipt++;
    } else {
      *kpt = *jpt;
      jpt++;
    }
    kpt++;
  }
  // mem_free(&left);
  // mem_free(&right);
}

static void copy_f(data_t* source, data_t* dest, int n) {
  assert(dest);
  assert(source);

  data_t* end = source + n;
  while (source < end) {
    *dest++ = *source++;
  }
}

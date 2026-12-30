// Copyright (c) 2012 MIT License by 6.172 Staff

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(int argc, char * argv[]) {  // What is the type of argv?
  int i = 5;
  // The & operator here gets the address of i and stores it into pi
  int * pi = &i;
  // The * operator here dereferences pi and stores the value -- 5 --
  // into j.
  int j = *pi;

  char c[] = "6.172";
  char * pc = c;  // Valid assignment: c acts like a pointer to c[0] here.
  char d = *pc;
  printf("char d = %c\n", d);  // What does this print?

  // the above prints '6'

  // compound types are read right to left in C.
  // pcp is a pointer to a pointer to a char, meaning that
  // pcp stores the address of a char pointer.
  char ** pcp;
  pcp = argv;  // Why is this assignment valid?

  // valid because argv can be understood as an array of strings, and pcp points to the first element of the first string

  const char * pcc = c;  // pcc is a pointer to char constant
  char const * pcc2 = c;  // What is the type of pcc2?

  // i don't understand the difference between pcc and pcc2
  // what does calling 'const' on a pointer do? does it make it so that the pointer can't be set to target another memory address?
  // or does it make it so that c can't be changed, which is done through the pointer, not c itself?

  // For each of the following, why is the assignment:
  // *pcc = '7';  // invalid?
  pcc = *pcp;  // valid?
  pcc = argv[0];  // valid?

  // not sure why the first is invalid
  // second is valid because pcc points to a string (char array), and argv[0] is also a string. 
  // const pcc appears to prevent changing the char through it, not the pointer itself
  // third is valid because argv[0] is the same thing as *pcp 

  char * const cp = c;  // cp is a const pointer to char
  // For each of the following, why is the assignment:
  // cp = *pcp;  // invalid?
  // cp = *argv;  // invalid?
  *cp = '!';  // valid?

  // the first is invalid because cp is const. the pointer itself can't be changed, but the contents it points to can be
  // cp = *argv is invalid for the same reason
  // *cp = '!' is valid because cp points to c, which can be changed to another char

  const char * const cpc = c;  // cpc is a const pointer to char const
  // For each of the following, why is the assignment:
  // cpc = *pcp;  // invalid?
  // cpc = argv[0];  // invalid?
  // *cpc = '@';  // invalid?

  //first is invalid because cpc is const, and can't be set to reference another pointer
  //second is valid for the same reason. argv[0] is the same as *pcp
  // third is invalid because cpc points to a pointer to const char, so *cpc is still a pointer to a char, not the char itself. 
  // is the above statement true?

  return 0;
}

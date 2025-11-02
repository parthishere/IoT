#ifndef __HUFFMAN_H__
#define __HUFFMAN_H__


// C program for Huffman Coding 
#include <stdio.h> 
#include <stdlib.h> 
#include <string.h>

struct MinHeapNode* buildHuffmanTree(char data[], 
									int freq[], int size) ;
void HuffmanCodes(char data[], int freq[], int size) ;
// void createInputArrays(const char* str, char** charArr, int** freqArr, int* size);
void createInputArrays(const unsigned char* arr, int len, unsigned char** valArr, int** freqArr, int* size);\
void printCodes(struct MinHeapNode* root, int arr[], 
				int top) ;

void storeCodes(struct MinHeapNode* root, int arr[], int top, char** codes, int* codesIndex);
char** getHuffmanCodes(struct MinHeapNode* root, int size);
// void createBitStream(const unsigned char* arr, int len, char* bitStream);
void createBitStream(const unsigned char* arr, int len, unsigned char* bitStream, int* bitStreamSize);
#endif // !__HUFFMAN_H__
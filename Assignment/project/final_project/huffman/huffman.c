#include "huffman.h"



struct node
{
    unsigned int w;        // Weight
    unsigned short p;      // Parent
    unsigned short c0, c1; // 0 / 1
    unsigned char cl;      // Code length
};

void huff_cod(const char *input, char **output, size_t *outlen)
{
    // Iterators and general purpose variables
    int i, j;

    // Build frequency table
    unsigned int ftable[256] = {0}; // Counts occurrences per word
    unsigned char dirtab[256];      // Redirection table

    for (i = 0; input[i]; i++) // Iterate through string
        ftable[(unsigned char)input[i]]++; // Increase counter for that character

    // Build tree
    struct node tree[512000] = {0}; // Memory to store the tree
    unsigned short fnodes[256];     // List of free sub-trees
    unsigned short a, b;            // a = smallest node; b = second smallest

    j = 0;
    for (i = 0; i < 256; i++) // Initialize leaves and free nodes
    {
        if (ftable[i])
        {
            dirtab[i] = j;
            fnodes[j] = j;
            tree[j].w = ftable[i];
            j++;
        }
    }
    unsigned short inode = j;      // Next free node
    unsigned short lfnode = j - 1; // Last occupied position in fnodes

    while (lfnode > 0) // Iterate until the tree is complete
    {
        if (tree[fnodes[0]].w < tree[fnodes[1]].w) // Initialize a and b
        {
            a = 0;
            b = 1;
        }
        else
        {
            b = 0;
            a = 1;
        }

        for (i = 2; i <= lfnode; i++) // Find two smallest nodes
        {
            unsigned int w = tree[fnodes[i]].w;
            if (w < tree[fnodes[a]].w)
            {
                b = a;
                a = i;
            }
            else
            {
                if (w < tree[fnodes[b]].w)
                    b = i;
            }
        }
        // Fill data
        unsigned short _a = fnodes[a];
        unsigned short _b = fnodes[b];
        tree[_a].p = inode;
        tree[_b].p = inode;
        tree[inode].c0 = tree[_a].cl <= tree[_b].cl ? _a : _b;
        tree[inode].c1 = tree[_a].cl > tree[_b].cl ? _a : _b;
        tree[inode].w = tree[_a].w + tree[_b].w;
        tree[inode].cl = tree[_a].cl + 1;

        fnodes[a] = inode++; // Replaces free node a with the newly created node
        fnodes[b] = fnodes[lfnode--]; // Replaces free node b with the last free node;

    } // End tree building

	for(i = 0; i < inode; i++) printf("%d> p = %hu, c0 = %hu, c1 = %hu, w = %6u, cl = %uc\n", i, tree[i].p, tree[i].c0, tree[i].c1, tree[i].w, tree[i].cl);


    // Encode string
    unsigned char stack[256]; // Traversed nodes stack
    unsigned char stackp = 0; // Stack pointer
    size_t inlen = strlen(input);

    size_t bufsize = inlen * 2 + 256 * sizeof(unsigned int) + sizeof(size_t);
    *output = (char *)malloc(bufsize);
    char *outptr = *output;

    memcpy(outptr, &inlen, sizeof(size_t));
    outptr += sizeof(size_t);
    memcpy(outptr, ftable, 256 * sizeof(unsigned int));
    outptr += 256 * sizeof(unsigned int);

    unsigned char mask = 0x80;
    unsigned char byte = 0x00;
    for (i = 0; input[i]; i++) // Encode all bytes
    {
        unsigned char inraw = (unsigned char)input[i];
        unsigned short curr = dirtab[inraw];

        while (tree[curr].p) // Iterate backwards through the tree
        {
            stack[stackp++] = (curr == tree[tree[curr].p].c1) ? 0xFF : 0x00; // Add bit to the pointer
            curr = tree[curr].p;
        }

        while (stackp)
        {
            byte |= mask & stack[--stackp];
            mask >>= 1;
            if (!mask)
            {
                mask = 0x80;
                *outptr++ = byte;
                byte = 0x00;
            }
        }
    }
    if (mask != 0x80)
        *outptr++ = byte;

    *outlen = outptr - *output;

    printf("Encoded string (in hexadecimal):\n");
    for (size_t i = 0; i < *outlen; i++)
    {
        printf("%02X ", (unsigned char)(*output)[i]);
    }
    printf("\n");
}



void huff_dec(const char *input, size_t inlen, char **output)
{
    // Iterators and general purpose variables
    int i, j;
    size_t length;

    // Build frequency table
    unsigned int ftable[256] = {0}; // Counts occurrences per word
    unsigned char dirtab[256];      // Inverse redirection table

    const char *inptr = input;
    memcpy(&length, inptr, sizeof(size_t));
    inptr += sizeof(size_t);
    memcpy(ftable, inptr, 256 * sizeof(unsigned int));
    inptr += 256 * sizeof(unsigned int);

    // Build tree
    struct node tree[512000] = {0}; // Memory to store the tree
    unsigned short fnodes[256];     // List of free sub-trees
    unsigned short a, b;            // a = smallest node; b = second smallest

    j = 0;
    for (i = 0; i < 256; i++) // Initialize leaves and free nodes
    {
        if (ftable[i])
        {
            dirtab[j] = i;
            fnodes[j] = j;
            tree[j].w = ftable[i];
            j++;
        }
    }
    unsigned short inode = j;      // Next free node
    unsigned short lfnode = j - 1; // Last occupied position in fnodes

    while (lfnode > 0) // Iterate until the tree is complete
    {
        if (tree[fnodes[0]].w < tree[fnodes[1]].w) // Initialize a and b
        {
            a = 0;
            b = 1;
        }
        else
        {
            b = 0;
            a = 1;
        }

        for (i = 2; i <= lfnode; i++) // Find two smallest nodes
        {
            unsigned int w = tree[fnodes[i]].w;
            if (w < tree[fnodes[a]].w)
            {
                b = a;
                a = i;
            }
            else
            {
                if (w < tree[fnodes[b]].w)
                    b = i;
            }
        }
        // Fill data
        unsigned short _a = fnodes[a];
        unsigned short _b = fnodes[b];
        tree[_a].p = inode;
        tree[_b].p = inode;
        tree[inode].c0 = tree[_a].cl <= tree[_b].cl ? _a : _b;
        tree[inode].c1 = tree[_a].cl > tree[_b].cl ? _a : _b;
        tree[inode].w = tree[_a].w + tree[_b].w;
        tree[inode].cl = tree[_a].cl + 1;

        fnodes[a] = inode++; // Replaces free node a with the newly created node
        fnodes[b] = fnodes[lfnode--]; // Replaces free node b with the last free node;

    } // End tree building


	for(i = 0; i < inode; i++) printf("%d> p = %hu, c0 = %hu, c1 = %hu, w = %6u, cl = %uc\n", i, tree[i].p, tree[i].c0, tree[i].c1, tree[i].w, tree[i].cl);


    // Decode string
    *output = (char *)malloc(length + 1);
    char *outptr = *output;

    unsigned char mask = 0x80;
    unsigned char byte = *inptr++;
    for (i = 0; i < length; i++) // Decode to original size
    {
        unsigned short curr = inode - 1;
        while (tree[curr].cl) // Follow the branches
        {
            curr = byte & mask ? tree[curr].c1 : tree[curr].c0;
            mask >>= 1;
            if (!mask)
            {
                mask = 0x80;
                byte = *inptr++;
            }
        }
        *outptr++ = dirtab[curr];
    }
    *outptr = '\0';

    printf("Decoded string: %s\n", *output);
}
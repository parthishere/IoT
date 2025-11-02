#include "huffman.h"

#include "app.h"
// Include logging specifically for this .c file
#define INCLUDE_LOG_DEBUG 1
#include "src/log.h"



// This constant can be avoided by explicitly 
// calculating height of Huffman Tree 
#define MAX_TREE_HT 100 

// A Huffman tree node 
struct MinHeapNode { 

	// One of the input characters 
	char data; 

	// Frequency of the character 
	unsigned freq; 

	// Left and right child of this node 
	struct MinHeapNode *left, *right; 
}; 

// A Min Heap: Collection of 
// min-heap (or Huffman tree) nodes 
struct MinHeap { 

	// Current size of min heap 
	unsigned size; 

	// capacity of min heap 
	unsigned capacity; 

	// Array of minheap node pointers 
	struct MinHeapNode** array; 
}; 

// A utility function allocate a new 
// min heap node with given character 
// and frequency of the character 
struct MinHeapNode* newNode(char data, unsigned freq) 
{ 
	struct MinHeapNode* temp = (struct MinHeapNode*)malloc( 
		sizeof(struct MinHeapNode)); 

	temp->left = temp->right = NULL; 
	temp->data = data; 
	temp->freq = freq; 

	return temp; 
} 

// A utility function to create 
// a min heap of given capacity 
struct MinHeap* createMinHeap(unsigned capacity) 

{ 

	struct MinHeap* minHeap 
		= (struct MinHeap*)malloc(sizeof(struct MinHeap)); 

	// current size is 0 
	minHeap->size = 0; 

	minHeap->capacity = capacity; 

	minHeap->array = (struct MinHeapNode**)malloc( 
		minHeap->capacity * sizeof(struct MinHeapNode*)); 
	return minHeap; 
} 

// A utility function to 
// swap two min heap nodes 
void swapMinHeapNode(struct MinHeapNode** a, 
					struct MinHeapNode** b) 

{ 

	struct MinHeapNode* t = *a; 
	*a = *b; 
	*b = t; 
} 

// The standard minHeapify function. 
void minHeapify(struct MinHeap* minHeap, int idx) 

{ 

	int smallest = idx; 
	unsigned int left = 2 * idx + 1;
	unsigned int right = 2 * idx + 2;

	if (left < minHeap->size && minHeap->array[left]->freq 	< minHeap->array[smallest]->freq) 
		smallest = left; 

	if (right < minHeap->size && minHeap->array[right]->freq < minHeap->array[smallest]->freq) 
		smallest = right; 

	if (smallest != idx) { 
		swapMinHeapNode(&minHeap->array[smallest], 
						&minHeap->array[idx]); 
		minHeapify(minHeap, smallest); 
	} 
} 

// A utility function to check 
// if size of heap is 1 or not 
int isSizeOne(struct MinHeap* minHeap) 
{ 

	return (minHeap->size == 1); 
} 

// A standard function to extract 
// minimum value node from heap 
struct MinHeapNode* extractMin(struct MinHeap* minHeap) 

{ 

	struct MinHeapNode* temp = minHeap->array[0]; 
	minHeap->array[0] = minHeap->array[minHeap->size - 1]; 

	--minHeap->size; 
	minHeapify(minHeap, 0); 

	return temp; 
} 

// A utility function to insert 
// a new node to Min Heap 
void insertMinHeap(struct MinHeap* minHeap, 
				struct MinHeapNode* minHeapNode) 

{ 

	++minHeap->size; 
	int i = minHeap->size - 1; 

	while (i && (minHeapNode->freq < minHeap->array[(i - 1) / 2]->freq)) { 

		minHeap->array[i] = minHeap->array[(i - 1) / 2]; 
		i = (i - 1) / 2; 
	} 

	minHeap->array[i] = minHeapNode; 
} 

// A standard function to build min heap 
void buildMinHeap(struct MinHeap* minHeap) 

{ 

	int n = minHeap->size - 1; 
	int i; 

	for (i = (n - 1) / 2; i >= 0; --i) 
		minHeapify(minHeap, i); 
} 

// A utility function to print an array of size n 
void printArr(int arr[], int n) 
{ 
	int i; 
	for (i = 0; i < n; ++i) 
		printf("%d", arr[i]); 

	printf("\n"); 
} 

// Utility function to check if this node is leaf 
int isLeaf(struct MinHeapNode* root) 

{ 

	return !(root->left) && !(root->right); 
} 

// Creates a min heap of capacity 
// equal to size and inserts all character of 
// data[] in min heap. Initially size of 
// min heap is equal to capacity 
struct MinHeap* createAndBuildMinHeap(char data[], 
									int freq[], int size) 

{ 

	struct MinHeap* minHeap = createMinHeap(size); 

	for (int i = 0; i < size; ++i) 
		minHeap->array[i] = newNode(data[i], freq[i]); 

	minHeap->size = size; 
	buildMinHeap(minHeap); 

	return minHeap; 
} 

// The main function that builds Huffman tree 
struct MinHeapNode* buildHuffmanTree(char data[], 
									int freq[], int size) 

{ 
	struct MinHeapNode *left, *right, *top; 

	// Step 1: Create a min heap of capacity 
	// equal to size. Initially, there are 
	// modes equal to size. 
	struct MinHeap* minHeap 
		= createAndBuildMinHeap(data, freq, size); 

	// Iterate while size of heap doesn't become 1 
	while (!isSizeOne(minHeap)) { 

		// Step 2: Extract the two minimum 
		// freq items from min heap 
		left = extractMin(minHeap); 
		right = extractMin(minHeap); 

		// Step 3: Create a new internal 
		// node with frequency equal to the 
		// sum of the two nodes frequencies. 
		// Make the two extracted node as 
		// left and right children of this new node. 
		// Add this node to the min heap 
		// '$' is a special value for internal nodes, not 
		// used 
		top = newNode('$', left->freq + right->freq); 

		top->left = left; 
		top->right = right; 

		insertMinHeap(minHeap, top); 
	} 

	// Step 4: The remaining node is the 
	// root node and the tree is complete. 
	return extractMin(minHeap); 
} 

// Prints huffman codes from the root of Huffman Tree. 
// It uses arr[] to store codes 
void printCodes(struct MinHeapNode* root, int arr[], 
				int top) 

{ 

	// Assign 0 to left edge and recur 
	if (root->left) { 

		arr[top] = 0; 
		printCodes(root->left, arr, top + 1); 
	} 

	// Assign 1 to right edge and recur 
	if (root->right) { 

		arr[top] = 1; 
		printCodes(root->right, arr, top + 1); 
	} 

	// If this is a leaf node, then 
	// it contains one of the input 
	// characters, print the character 
	// and its code from arr[] 
	if (isLeaf(root)) { 

		printf("%02X: ", root->data); 
		printArr(arr, top); 
	} 
} 

// The main function that builds a 
// Huffman Tree and print codes by traversing 
// the built Huffman Tree 
void HuffmanCodes(char data[], int freq[], int size) 

{ 
	// Construct Huffman Tree 
	struct MinHeapNode* root 
		= buildHuffmanTree(data, freq, size); 

	// Print Huffman codes using 
	// the Huffman tree built above 
	int arr[MAX_TREE_HT], top = 0; 

	printCodes(root, arr, top); 
} 

void createInputArrays(const unsigned char* arr, int len, unsigned char** valArr, int** freqArr, int* size) {
    int freq[256] = {0};

    // Count the frequency of each byte value in the array
    for (int i = 0; i < len; i++) {
        freq[arr[i]]++;
    }

    // Count the number of distinct byte values
    int distinctValues = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            distinctValues++;
        }
    }

    // Allocate memory for byte value and frequency arrays
    *valArr = (unsigned char*)malloc(distinctValues * sizeof(unsigned char));
    *freqArr = (int*)malloc(distinctValues * sizeof(int));

    // Fill the byte value and frequency arrays
    int index = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            (*valArr)[index] = (unsigned char)i;
            (*freqArr)[index] = freq[i];
            index++;
        }
    }

    *size = distinctValues;
}




// Function to store Huffman codes in an array
void storeCodes(struct MinHeapNode* root, int arr[], int top, char** codes, int* codesIndex) {
    if (root->left) {
        arr[top] = 0;
        storeCodes(root->left, arr, top + 1, codes, codesIndex);
    }

    if (root->right) {
        arr[top] = 1;
        storeCodes(root->right, arr, top + 1, codes, codesIndex);
    }

    if (isLeaf(root)) {
        codes[*codesIndex] = (char*)malloc((top + 1) * sizeof(char));
        for (int i = 0; i < top; i++) {
            codes[*codesIndex][i] = arr[i] + '0';
        }
        codes[*codesIndex][top] = '\0';
        (*codesIndex)++;
    }
}

// Function to get Huffman codes as binary strings
char** getHuffmanCodes(struct MinHeapNode* root, int size) {
    char** codes = (char**)malloc(size * sizeof(char*));
    int arr[MAX_TREE_HT];
    int top = 0;
    int codesIndex = 0;

    storeCodes(root, arr, top, codes, &codesIndex);

    return codes;
}

// // Function to create a bit stream from the original array and Huffman codes
void createBitStream(const unsigned char* arr, int len, unsigned char * bitStream, int * bitStreamSize) {

    unsigned char* valArr;
    int* freqArr;
    int size;

    createInputArrays(arr, len, &valArr, &freqArr, &size);

    PRINT_LOG("Original array: ");
    for (int i = 0; i < len; i++) {
        PRINT_LOG("0x%02x ", arr[i]);
    }
    PRINT_LOG("\n");
    PRINT_LOG("Distinct values: ");
    for (int i = 0; i < size; i++) {
        PRINT_LOG("0x%02x ", valArr[i]);
    }
    PRINT_LOG("\n");
    PRINT_LOG("Frequencies: ");
    for (int i = 0; i < size; i++) {
        PRINT_LOG("%d ", freqArr[i]);
    }
    PRINT_LOG("\n");

    // Build the Huffman tree
    struct MinHeapNode* root = buildHuffmanTree((char*)valArr, freqArr, size);

    // Get the Huffman codes as binary strings
    char** codes = getHuffmanCodes(root, size);
	
    // Print the Huffman codes
    PRINT_LOG("Huffman codes:\n");
    for (int i = 0; i < size; i++) {
        PRINT_LOG("0x%02x: %s\n", valArr[i], codes[i]);
    }

	 (void)bitStream;
	 (void)bitStreamSize;
}


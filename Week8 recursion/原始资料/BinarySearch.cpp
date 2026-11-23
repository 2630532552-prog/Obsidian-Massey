// Implement iterative Binary Search

#include <iostream>
using namespace std;

// A iterative binary search function. It returns
// location of key in given array arr[low...high] if present,
// otherwise -1
// int binarySearch(int arr[], int low, int high, int key){
// 	while (low <= high) {
// 		int mid = low + (high - low) / 2;
//
// 		// Check if key is present at mid
// 		if (arr[mid] == key)
// 			return mid;
//
// 		// If key greater, ignore left half
// 		if (arr[mid] < key)
// 			low = mid + 1;
//
// 		// If key is smaller, ignore right half
// 		else
// 			high = mid - 1;
// 	}
//
// 	// if we reach here, then element was not present
// 	return -1;
// }

//// Recursive binary search function
//int binarySearch(int arr[], int low, int high, int key){
int binarySearch(int *arr, int low, int high, int key){
	// base case 1: not found key
	if (low > high) {
		return -1;
	}
	int mid = low + (high - low) / 2;
	// base case 2: found key
	if (arr[mid] == key){
		return mid;
	}
	// If key greater, ignore left half, move to the righ half
	if (arr[mid] < key){
		return binarySearch(arr,mid+1,high,key);
	}else{
	// If key is smaller, ignore right half, move to the left half
		return binarySearch(arr,low,mid-1,key);
	}
}

int main(void)
{
	int arr[] = {10,14,19,26,27,31,33,35,42,44};
	int key = 44;
	int size = sizeof(arr) / sizeof(arr[0]);
	int result = binarySearch(arr, 0, size - 1, key);
	(result == -1)
		? cout << "Element is not present in array"<<endl
		: cout << "Element " << key << " is found at index " << result << endl;
	return 0;
}

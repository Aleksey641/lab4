#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void onesort(int arr[], int n) {
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - i - 1; j++) {
			if (arr[j] > arr[j + 1]) {
				int a = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = a;
			}
		}
	}

}

void twosort(int arr[], int n) {
	for (int i = 1; i < n; ++i) {
		int k = i;
		while (k > 0 && arr[k - 1] > arr[k]) {
			int t = arr[k - 1];
			arr[k - 1] = arr[k];
			arr[k] = t;
			k -= 1;
		}
	}
}

void merge(int arr[], int left, int mid, int right) {
	int i, j, k;
	int n1 = mid - left + 1;
	int n2 = right - mid;

	int* L = (int*)malloc(n1 * sizeof(int));
	int* R = (int*)malloc(n2 * sizeof(int));

	for (i = 0; i < n1; i++)
		L[i] = arr[left + i];
	for (j = 0; j < n2; j++)
		R[j] = arr[mid + 1 + j];

	i = 0;
	j = 0;
	k = left;

	while (i < n1 && j < n2) {
		if (L[i] <= R[j]) {
			arr[k] = L[i];
			i++;
		}
		else {
			arr[k] = R[j];
			j++;
		}
		k++;
	}

	while (i < n1) {
		arr[k] = L[i];
		i++;
		k++;
	}

	while (j < n2) {
		arr[k] = R[j];
		j++;
		k++;
	}

	free(L);
	free(R);
}

void threesort(int arr[], int left, int right) {
	if (left < right) {
		int mid = left + (right - left) / 2;
		threesort(arr, left, mid);
		threesort(arr, mid + 1, right);
		merge(arr, left, mid, right);
	}
}

int main() {
	srand(time(NULL));

	int randnumone = 10 + rand() % (1000 - 10);
	int randnumtwo = 1000 + rand() % (10000 - 1000);
	int randnumthree = 10000 + rand() % (100000 - 10000);
	int randnumfour = 100000 + rand() % (110000 - 100000);
	int var[4] = { randnumone, randnumtwo, randnumthree, randnumfour };

	printf("                Time         Lenght\n");

	for (int j = 0; j < 4; j++) {

		int* arr1 = (int*)malloc(var[j] * sizeof(int));
		if (arr1 == NULL) {
			printf("Error memory1");
			return 1;
		}

		for (int i = 0; i < var[j]; i++) {
			arr1[i] = rand() % 1000;
		}

		clock_t star = clock();
		onesort(arr1, var[j]);
		clock_t end = clock();
		double seconds = (double)(end - star) / CLOCKS_PER_SEC;
		printf("Bubble sort: %.9f sec | %d \n", seconds, var[j]);

		clock_t st = clock();
		twosort(arr1, var[j]);
		clock_t en = clock();
		double seconds2 = (double)(en - st) / CLOCKS_PER_SEC;
		printf("Insert sort: %.9f sec | %d \n", seconds2, var[j]);

		int arrsize = sizeof(arr1) / sizeof(arr1[0]);

		clock_t s = clock();
		threesort(arr1, 0, arrsize);
		clock_t e = clock();
		double seconds3 = (double)(e - s) / CLOCKS_PER_SEC;
		printf("Merge sort: %.9f sec  | %d \n", seconds3, var[j]);

		printf("----------------------------------\n");

		free(arr1);
	}

	return 0;

}
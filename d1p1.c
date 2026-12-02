#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_VAL 1000

typedef struct {
	int numbers;
	int count;
} Freq;

int compare(const void* a, const void* b) {
	Freq* fa = (Freq*)a;
	Freq* fb = (Freq*)b;
	return fa->count - fb->count;
}

int main()
{
	FILE* fp;

	fp = fopen("input.txt", "r");

	if (!fp) {
		printf("failed to open input.txt\n");
		return 1;
	}

	int count = 0;
	int temp;

	while (fscanf(fp, "%d", &temp) == 1)
		count++;

	if (count == 0) {
		printf("No numbers found in the file\n");
		fclose(fp);
		return 1;
	}

	int* arr = (int*) malloc(count * sizeof(int));

	if (!arr) {
		printf("arr not allocated\n");
		fclose(fp);
		return 1;
	}

	rewind(fp);

	for (int i = 0; i < count; i++) {
		fscanf(fp, "%d", &arr[i]);
	}

	fclose(fp);

	int freq[MAX_VAL] = {0};

	for (int i = 0; i < count; i++) {
		freq[arr[i]]++;
	}

	Freq list[MAX_VAL];
	int unique = 0;

	for (int i = 0; i < MAX_VAL; i++) {
		if(freq[i] > 0) {
			list[unique].numbers = i;
			list[unique].count = freq[i];
			unique++;
		}
	}

	qsort(list, unique, sizeof(Freq), compare);

	for (int i = 0; i < unique; i++) {
		printf("%d occurs %d time(s)\n", list[i].numbers, list[i].count);

	}
	
	free(arr);
	return 0;
}	
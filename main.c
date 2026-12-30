#include <stdio.h>
#include <stdlib.h>

#define DEF_SIZE 256

typedef struct index_s {
	size_t* index;
	size_t cap;
	size_t siz;
} index_t;

int index_append(index_t* id, long ln) {
	if(id->siz + 1 >= id->cap) {
		id->cap *= 2;
		id->index = realloc(id->index, id->cap * sizeof(*id->index));
	}
	
	return 0;
};

int main() {

	FILE* tmp_file = fopen(".tmp", "w");

	index_t id = (index_t) {
		.index = malloc(sizeof(*id.index) * DEF_SIZE),
		.cap = DEF_SIZE,
		.siz = 0
	};
	
	/*read part */
	char* line = NULL;
	size_t cap = 0;
	
	while(1) {
		size_t len = getline(&line, &len, stdin);
		if(len == 2 && line[0] == '.') break;
		id.index[id.siz] = ftell(tmp_file);
		fwrite(line, sizeof(char), len, tmp_file);
		id.siz++;
	}
	for(int i = 0; i < id.siz; i++)
		printf("index[%d] %zu\n", i, id.index[i]);
	fflush(tmp_file);
	fclose(tmp_file);
	/*    remove(tmp_file); */
	return 0;
}

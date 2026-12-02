#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <unistd.h>

struct kernel {
	uint64_t K;
	uint64_t alpha;
};

#define UDEBUG
#define BASE_KERNEL_ARRAY_SIZE 100

int main(int argc, char **argv) {
	int Err=1;
	int NO_OUTPUT_FILE=0;
	struct kernel *aok=malloc(sizeof(struct kernel)*BASE_KERNEL_ARRAY_SIZE);
	if(aok==NULL) goto L0;

	uint64_t aok_size=BASE_KERNEL_ARRAY_SIZE;
	uint64_t aok_head=0;
	uint64_t delta=2;
	int deny;
	uint64_t index=0;

	if(argc==1) NO_OUTPUT_FILE=1;

	FILE *fp=fopen(argv[1], "w");
	if(fp==NULL && NO_OUTPUT_FILE==0) {
		puts("ERROR: FILE NAME.");
		goto L1;
	}

	while(1) {
		deny=0;
		for(uint64_t i=0 ; i<aok_head ; ++i) {
			if(delta==aok[i].K*aok[i].alpha) {
				#ifndef UDEBUG
					printf("%"PRIu64" PASSED. (%s:%d)\n", delta, __FILE__, __LINE__);
				#endif
				deny=1;
				++aok[i].K;
			}
		}
		if(deny==0) {
			printf("%"PRIu64"|\t%"PRIu64"\n",index, delta);
			if(NO_OUTPUT_FILE==0) {
				fprintf(fp, "%"PRIu64"|\t%"PRIu64"\n", index, delta);
				fflush(fp);	
			}
			index++;

			/* Build a kernel */
			if(aok_head>=aok_size) {
				#ifndef UDEBUG
					printf("Change aok capacity (%s:%d)\n", __FILE__, __LINE__);
				#endif

				aok_size*=2;
				struct kernel *tmp=realloc(aok, aok_size*sizeof(struct kernel));
				if(tmp==NULL) goto L2;
				aok=tmp;
			}
			#ifndef UDEBUG
				printf("Kernel Created for alpha=%"PRIu64" (%s:%d)\n", delta, __FILE__, __LINE__);
			#endif

			aok[aok_head].K=2;
			aok[aok_head].alpha=delta;
			++aok_head;
		}
		++delta;

		// usleep(1);
	}

	Err=0;
L2:
	fclose(fp);
L1:
	free(aok);
L0:
	return Err;
}

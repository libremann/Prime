#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <unistd.h>

struct kernel {
	size_t K;
	size_t alpha;
};

#define BASE_KERNEL_ARRAY_SIZE 100

int main(int argc, char **argv) {
	int Err=1;
	FILE *fp=NULL;
	struct kernel *aok=malloc(sizeof(struct kernel)*BASE_KERNEL_ARRAY_SIZE);
	if(aok==NULL) goto L0;

	size_t aok_size=BASE_KERNEL_ARRAY_SIZE;
	size_t aok_head=0;
	size_t delta=2;
	int deny;
	size_t index=0;

	if(argc>1) {
		fp=fopen(argv[1], "w");
		if(fp==NULL) {
			puts("FILE ERROR");
			goto L1;
		}
	}
	
	while(1) {
		deny=0;
		for(size_t i=0 ; i<aok_head ; ++i) {
			if(aok[i].K<=(SIZE_MAX/aok[i].alpha) && /* Checking for Integer Overflow */
			   delta==aok[i].K*aok[i].alpha) {
				#ifdef DEBUG
					printf("%zu PASSED. (%s:%d)\n", delta, __FILE__, __LINE__);
				#endif
				deny=1;
				++aok[i].K;
			}
		}
		if(deny==0) {
			printf("%zu|\t%zu\n",index, delta);
			if(fp!=NULL) {
				fprintf(fp, "%zu|\t%zu\n", index, delta);
				fflush(fp);	
			}
			if(index!=SIZE_MAX) ++index;
			else goto L2;

			/* Build a kernel */
			if(aok_head>=aok_size) {
				#ifdef DEBUG
					printf("Change aok capacity (%s:%d)\n", __FILE__, __LINE__);
				#endif

				if(aok_size>(SIZE_MAX/(2*sizeof(struct kernel)))) goto L2;
				aok_size*=2;
				struct kernel *tmp=realloc(aok, aok_size*sizeof(struct kernel));
				if(tmp==NULL) goto L2;
				aok=tmp;
			}
			#ifdef DEBUG
				printf("Kernel Created for alpha=%zu (%s:%d)\n", delta, __FILE__, __LINE__);
			#endif

			aok[aok_head].K=2;
			aok[aok_head].alpha=delta;
			++aok_head;
		}
		if(delta!=SIZE_MAX) ++delta;
		else goto L2;

		// usleep(1);
	}

L2:
	if(fp!=NULL) fclose(fp);
L1:
	free(aok);
L0:
	return Err;
}

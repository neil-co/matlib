#include <stdlib.h>
#include <stdio.h>

int main(){
    int count = 6;
    int *data;
    data = malloc(count * sizeof *data);

    if (data == NULL){
        return 1;
    }

   int i = 0;
   
   while (i < count){
       data[i] = 0;
       i = i+1;
   }

   printf("%d\n", data[3]);
   free(data);

   return 0;
}

#include "core.h"
#include <stdio.h>
#include <string.h>
int main(void){char line[CAP],out[CAP];puts("Secure AI | /help | /exit");while(printf("> "),fflush(stdout),fgets(line,sizeof line,stdin)){if(!strchr(line,'\n')&&!feof(stdin)){int c;while((c=getchar())!='\n'&&c!=EOF);puts("Input too long");continue;}line[strcspn(line,"\r\n")]=0;if(handle(line,out)==4)break;puts(out);}return 0;}

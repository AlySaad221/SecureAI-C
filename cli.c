#include "core.h"
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif
int main(void){
#ifdef _WIN32
UINT oldIn=GetConsoleCP(),oldOut=GetConsoleOutputCP();
SetConsoleCP(CP_UTF8);SetConsoleOutputCP(CP_UTF8);
#endif
char line[CAP],out[CAP];puts("Sentrix | /help | /exit");while(printf("> "),fflush(stdout),fgets(line,sizeof line,stdin)){if(!strchr(line,'\n')&&!feof(stdin)){int c;while((c=getchar())!='\n'&&c!=EOF);puts("Input too long");continue;}line[strcspn(line,"\r\n")]=0;if(handle(line,out)==4)break;puts(out);}
#ifdef _WIN32
if(oldIn)SetConsoleCP(oldIn);
if(oldOut)SetConsoleOutputCP(oldOut);
#endif
return 0;}




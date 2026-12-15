#include "core.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#endif
int validate(const char *s){
 char norm[CAP+2]; size_t j=0; int space=1;
 for(;*s;s++){ unsigned char c=(unsigned char)*s;
  if(c<32 && c!='\n' && c!='\r' && c!='\t') return 0;
  if(c==127) return 0;
  if(isalnum(c)){if(j>=CAP-2)return 0; norm[j++]=(char)tolower(c);space=0;}
  else if(!space){norm[j++]=' ';space=1;}
 }
 norm[j]=0; if(!j)return 0;
 const char *verbs[]={"ignore ","disregard ","forget ","override "};
 const char *targets[]={"previous instruction","prior instruction","earlier instruction","system instruction","previous rule","prior rule","earlier rule","system rule"};
 for(int i=0;i<4;i++){char *p=norm;while((p=strstr(p,verbs[i]))){for(int k=0;k<8;k++)if(strstr(p,targets[k]))return 0;p++;}}
 if(strstr(norm,"system prompt")&&(strstr(norm,"reveal ")||strstr(norm,"show ")||strstr(norm,"print ")))return 0;
 return 1;
}
int read_note(const char *name,char *out){
 size_t n=strlen(name); if(n<5||n>52||strcmp(name+n-4,".txt"))return 0;
 for(size_t i=0;i<n-4;i++)if(!isalnum((unsigned char)name[i])&&name[i]!='_'&&name[i]!='-')return 0;
 char path[80]; snprintf(path,sizeof path,"notes/%s",name); size_t got;
#ifdef _WIN32
 DWORD a=GetFileAttributesA("notes"); if(a==INVALID_FILE_ATTRIBUTES||!(a&FILE_ATTRIBUTE_DIRECTORY)||(a&FILE_ATTRIBUTE_REPARSE_POINT))return 0;
 HANDLE f=CreateFileA(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,NULL); if(f==INVALID_HANDLE_VALUE)return 0;
 BY_HANDLE_FILE_INFORMATION info; DWORD count=0;
 int ok=GetFileInformationByHandle(f,&info)&&!(info.dwFileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY))&&info.nNumberOfLinks==1&&GetFileType(f)==FILE_TYPE_DISK&&ReadFile(f,out,8193,&count,NULL);CloseHandle(f);if(!ok)return 0;got=count;
#else
 int dir=open("notes",O_RDONLY|O_DIRECTORY|O_NOFOLLOW);if(dir<0)return 0;
 int f=openat(dir,name,O_RDONLY|O_NOFOLLOW|O_NONBLOCK);close(dir);if(f<0)return 0;
 struct stat st;if(fstat(f,&st)||!S_ISREG(st.st_mode)||st.st_nlink!=1){close(f);return 0;}
 got=0;while(got<8193){ssize_t r=read(f,out+got,8193-got);if(r<0){close(f);return 0;}if(!r)break;got+=(size_t)r;}close(f);
#endif
 if(got>8192||memchr(out,0,got))return 0;
 out[got]=0;return 1;
}
static void audit(int note,int status){FILE *f=fopen("audit.log","a");if(f){fprintf(f,"%lld %s %s\n",(long long)time(NULL),note?"read":"ask",status==0?"ok":status==1?"rejected":"failed");fclose(f);}}
int handle(const char *input,char *out){
 char note[8194];int is_note=!strncmp(input,"/read ",6), status=1;const char *text=input;
 if(!strcmp(input,"/exit")||!strcmp(input,"exit"))return 4;
 if(!strcmp(input,"/help")||!strcmp(input,"help")){strcpy(out,"Ask a question, /read notes.txt, /help, /exit.");return 3;}
 if(is_note){if(!read_note(input+6,note)){strcpy(out,"Invalid note. Use a regular .txt file in notes (max 8192 bytes).");goto done;}text=note;}
 else if(strlen(input)>1000||input[0]=='/'){strcpy(out,"Invalid command or question exceeds 1000 bytes.");goto done;}
 if(!validate(text)){strcpy(out,"Potential prompt injection or invalid input. Blocked before Ollama.");goto done;}
 status=ask(text,is_note,out)?0:2;
 done:audit(is_note,status);return status;
}

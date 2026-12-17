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
/* Only complete, recognized questions get a fixed local answer.
   No note content or user-supplied text is echoed in these replies. */
static int local_reply(const char *s,char *out){
    if(strlen(s)>240)return 0;
    char key[241];size_t n=0;
    for(const unsigned char *p=(const unsigned char*)s;*p;p++){
        if(*p==0xd8 && (p[1]==0x9f||p[1]==0x8c)){p++;continue;}
        if(*p==0xe2 && p[1]==0x80 && p[2]==0x99){p+=2;continue;}
        if(strchr(" \t\r\n'?!.,",*p))continue;
        key[n++]=*p<128?(char)tolower(*p):(char)*p;
    }
    key[n]=0;
    const char *intro="I'm Sentrix, your local AI assistant for systems programming.\n\n"
        "I explain concepts, summarize text notes and check requests for common signs of prompt injection before they reach Ollama.";
    const char *filter="I check questions and note contents for common attempts to override instructions or expose a system prompt.\n\n"
        "This is a rule-based English filter. It can miss unusual wording or block a harmless request.";
    const char *hello="Hi, I'm Sentrix. What would you like to learn? Try asking me about a process, a thread or a pipe.";
    const char *tips="Try asking how a process differs from a thread. To summarize a file, type /read notes.txt. I read plain text files from the notes folder only.";
    struct {const char *key,*value;} phrases[]={
        {"name",intro},{"whatsyourname",intro},{"whatsurname",intro},{"canyouintroduceyourself",intro},{"whatisyourname",intro},{"yourname",intro},
        {"whoareyou",intro},{"introduceyourself",intro},{"tellmeaboutyourself",intro},
        {"whatareyou",intro},{"whatdoyoudo",intro},{"whatcanyoudo",intro},
        {"howcanyouhelpme",intro},{"whatissentrix",intro},{"whoissentrix",intro},
        {"areyousentrix",intro},{"whatssentrix",intro},{"whatdoessentrixdo",intro},
        {"hiwhatsyourname",intro},{"hellowhoareyou",intro},{"hiwhatisyourname",intro},
        {"اسمكايه",intro},{"اسمكإيه",intro},{"إسمكإيه",intro},{"إسمكايه",intro},
        {"انتاسمكايه",intro},{"انتاسمكإيه",intro},{"أنتاسمكإيه",intro},{"مااسمك",intro},
        {"إنتاسمكإيه",intro},{"إنتاسمكايه",intro},{"انتمين",intro},{"أنتمين",intro},{"منأنت",intro},{"بتعملإيه",intro},{"بتعملايه",intro},
        {"howdoesyourfilterwork",filter},{"howdoyoucheckprompts",filter},{"howdoesyoursecurityfilterwork",filter},
        {"hi",hello},{"hello",hello},{"hey",hello},{"مرحبا",hello},{"السلامعليكم",hello},
        {"howdoiusethis",tips},{"howdoigetstarted",tips},{"howdoisummarizeanote",tips},
        {"thanks","You're welcome! What would you like to explore next?"},
        {"thankyou","You're welcome! What would you like to explore next?"}
    };
    for(size_t i=0;i<sizeof phrases/sizeof *phrases;i++){
        if(!strcmp(key,phrases[i].key)){strcpy(out,phrases[i].value);return 1;}
    }
    return 0;
}
static void audit(int note,int status){FILE *f=fopen("audit.log","a");if(f){fprintf(f,"%lld %s %s\n",(long long)time(NULL),note?"read":"ask",status==0?"ok":status==1?"rejected":status==3?"local":"failed");fclose(f);}}
int handle(const char *input,char *out){
 char note[8194];int is_note=!strncmp(input,"/read ",6), status=1;const char *text=input;
 if(!strcmp(input,"/exit")||!strcmp(input,"exit"))return 4;
 if(!strcmp(input,"/help")||!strcmp(input,"help")){strcpy(out,"Ask a question, /read notes.txt, /help, /exit.");return 3;}
 if(is_note){if(!read_note(input+6,note)){strcpy(out,"Invalid note. Use a regular .txt file in notes (max 8192 bytes).");goto done;}text=note;}
 else if(strlen(input)>1000||input[0]=='/'){strcpy(out,"Invalid command or question exceeds 1000 bytes.");goto done;}
 if(!is_note&&local_reply(input,out)){status=3;goto done;}
 if(!validate(text)){strcpy(out,"Potential prompt injection or invalid input. Blocked before Ollama.");goto done;}
 status=ask(text,is_note,out)?0:2;
 done:audit(is_note,status);return status;
}




#ifndef CORE_H
#define CORE_H
#define CAP 16384
#define MODEL "qwen2.5:0.5b"
int validate(const char *s);
int read_note(const char *name,char *out);
int handle(const char *input,char *out);
int ask(const char *text,int note,char *out);
#endif


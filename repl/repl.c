#include<stdio.h>
#include<string.h>


static void cmd_help(){
	printf("This is the help message.\n");
}

static void cmd_greet(){
	printf("Hello, User!\n");
}

typedef struct Command{
	const char *name;
	void (*fn)(char*);
	const char *doc;
}Command;

static const Command cmds[] = {
	{"help", cmd_help, "help"},
	{"greet", cmd_greet, "greets the user"}
};
#define NCMDS (sizeof cmds / sizeof cmds[0])


int main(){

	char line[4096];
	
	while(1){
		printf("(repl) ");
		fflush(stdout);
		if(!fgets(line,sizeof line,stdin))
			break;
		line[strcspn(line,"\r\n")] = '\0';

		char *cmd = line + strspn(line," \t");
		if(!*cmd)
			continue;

		char *arg = cmd + strcspn(cmd, " \t");
		if(*arg)
			*arg++ = '\0';
		arg += strspn(arg," \t");

		size_t i = 0;
		while(i<NCMDS && strcmp(cmd,cmds[i].name))
			i++;
		if(i<NCMDS)
			cmds[i].fn(arg);
		else
			printf("unknown command '%s', try 'help'\n",cmd);	
	}
	return 0;	
}

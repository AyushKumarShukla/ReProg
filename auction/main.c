#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<stdbool.h>
#include<unistd.h>
#include<math.h>

//STRUCT DEFS

typedef struct Command{
	const char *name;
	int (*fn)(char*,char*);
	const char *doc;
}Command;

typedef struct Item{
	int number;
	int value;
}Item;

typedef struct Items{
	Item* items;
	size_t count;
	size_t capacity;
}Items;

typedef struct Player{
	int purse_size;
	Items* items;
	int balance;
	const char* type;
	bool(*strategy)(Item*, int, int);
}Player;


typedef struct Auction{
	Items* items;
	Player* player1;
	Player* player2;
	int current_bid;
}Auction;

//FUNCTION DECLARATIONS
void print_list(Items* items);

#define BASE_10 10

static Auction auction = {0};

int getRandomValue(){
	int size = 4;
	int item_values[4] = {1,2,3,4};
	return ((rand()%size) + 1);

}

void insert(Items* list,int number, int value){
	if(list == NULL){
		printf("!BAD ARRAY POINTER\n");
		return;
	}
	if(list->count >= list->capacity){
		if(list->capacity == 0)
			list->capacity = 256;
		else
			list->capacity *= 2;
		list->items = realloc(list->items,list->capacity*(sizeof(list->items[0])));
	}
	list->items[list->count++] = (Item){number,value};
}

void print(Items* list){
	if(list==NULL){
		printf("!BAD ARRAY POINTER");
		return;
	}
	for(int i=0;i<list->count;i++){
		printf("{%d,%d} ",list->items[i].number,list->items[i].value);
	}
	return;
}

static int cmd_set(char* noun, char* arg){
	if(!strcmp(noun,"auction_size")){
		for(int x=0;x<(int)strtol(arg,NULL,BASE_10);x++)
			insert(auction.items, x, x%4+1);
	}
	else if(!strcmp(noun,"purse_sizes")){
		//set player purse sizes
		int ps = (int)strtol(arg,NULL,BASE_10);
		auction.player1->purse_size = auction.player2->purse_size = ps;
		auction.player1->balance = auction.player2->balance = ps;
	}
	else{
		printf("Unknown noun '%s', try 'help'\n",noun);
	}
	return 0;
}

static int cmd_describe(char* noun, char* null_arg){
	if(!strcmp(noun,"auction")){
		print_list(auction.items);		
	}
	else if(!strcmp(noun,"players")){
		printf("Player 1\tType:%s\tPurse size:%d\n",auction.player1->type,auction.player1->purse_size);
		printf("Player 2\tType:%s\tPurse size:%d\n",auction.player2->type,auction.player2->purse_size);
	}
	else{
		printf("Unknown noun '%s', try 'help'\n",noun);
	}
	return 0;
}

#define PLAYER_1_WINS 1
#define PLAYER_2_WINS 2

static int cmd_simulate(){
	printf("[AUCTION STARTING...]\n");
	Item* current_item;
	bool item_sold;
	for(size_t i=0;i<auction.items->count;i++){
		current_item = &(auction.items->items[i]);
		auction.current_bid = 0;
		printf("\n\t[Current Item:%d, Value: %d]\n",current_item->number,current_item->value);
		item_sold = false;

		while(!item_sold){
		sleep(1);
		if(auction.player1->strategy(current_item,auction.current_bid,auction.player1->balance)){
			auction.current_bid++;
			printf("Current Bid: %d LEADS: player1\n",auction.current_bid);
		}
		else{
			//player2 takes item
			auction.player2->balance -= auction.current_bid;
			insert(auction.player2->items,current_item->number,current_item->value);
			printf("\n\t[Player 2 wins Item %d with value %d]\n",current_item->number,current_item->value);
			printf("Player_1 Balance: %d\n",auction.player1->balance);
			printf("Player_2 Balance: %d\n",auction.player2->balance);
			item_sold = true;
			break;
		}
		
		if(auction.player2->strategy(current_item,auction.current_bid,auction.player2->balance)){
			auction.current_bid++;
			printf("Current Bid: %d LEADS: player2\n",auction.current_bid);
		}
		else{
			//player1 takes item
			auction.player1->balance -= auction.current_bid;
			insert(auction.player1->items,current_item->number,current_item->value);
			printf("\n\t[Player 1 wins Item %d with value %d]\n",current_item->number,current_item->value);
			printf("Player_1 Balance: %d\n",auction.player1->balance);
			printf("Player_2 Balance: %d\n",auction.player2->balance);
			item_sold = true;
			break;
			}
		}
	}
	printf("\n[FINAL WINNINGS]\n");
	printf("Player1: "); print(auction.player1->items);
	printf("\nPlayer2: "); print(auction.player2->items);
	printf("\n");
	return 0;
}

static const Command cmds[] = {
	{"set",	cmd_set, "sets size of noun"},
	{"describe", cmd_describe, "display information about noun"},
	{"simulate", cmd_simulate, "simulates the setup auction"}
};
#define NCMDS ((sizeof cmds)/(sizeof cmds[0]))


void print_list(Items* items){
	for(size_t i=0;i<items->count;i++)
		printf("Number: %d\tvalue: %d\n",items->items[i].number,items->items[i].value);
}

//PLAYER STRATEGIES
#define CAN_AFFORD ( (current_bid+1) <= balance )

bool aggressive_bidder(Item* current_item, int current_bid, int balance){
	if( CAN_AFFORD )
		return true;
	return false;
}

bool measured_bidder(Item* current_item, int current_bid, int balance){
	if((current_bid < current_item->value) && CAN_AFFORD)
		return true;
	return false;
}

int main(){
	//Initialize the auction variables
		
	char line[4096];
	auction.items = calloc(0, sizeof(Items));
	Player player1 = {0,NULL,0,"aggressive",aggressive_bidder};
	Player player2 = {0,NULL,0,"measured",measured_bidder};
	
	player1.items = calloc(0, sizeof(Items));
	player2.items = calloc(0, sizeof(Items));
	
	auction.player1 = &player1;
	auction.player2 = &player2;

	//repl
	while(1){
		printf("(auction) ");
		fflush(stdout);
		if(!fgets(line,sizeof line,stdin))
			break;
		line[strcspn(line,"\r\n")] = '\0';

		char *verb = strtok(line," ");
		char *noun = strtok(NULL," ");
		char *arg = strtok(NULL," ");
		
		size_t i=0;
		while(i<NCMDS && strcmp(verb,cmds[i].name))
				i++;
		if(i<NCMDS)
			cmds[i].fn(noun,arg);
		else
			printf("Unknown command '%s', try 'help'\n",verb);
	}
	return 0;
}

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

struct Trie{
	Trie *childNode[26];   
	char desc[1000];  
	
	int stringEnd;  
};

Trie *parent = NULL;

Trie *createNode(){
	Trie *newNode = (Trie*)malloc(sizeof(Trie));   
    newNode->stringEnd = 0;   

    for(int i = 0; i < 26; i++){
        newNode->childNode[i] = NULL;  
    }
    return newNode;
}

void push(Trie *parent, char *slang, char desc[]){
	Trie *curr = parent;
	
	for(int i = 0; i < strlen(slang); i++){
		int index = slang[i] - 'a';
		
		if(curr->childNode[index] == 0){
			curr->childNode[index] = createNode();	
		} 
		curr = curr->childNode[index];
	}
	
	if(curr->stringEnd == 1){
		puts("Successfully updated new slang word.");
	}else{
		puts("Successfully released a slang word.");
	}
	
	strcpy(curr->desc, desc);
	curr->stringEnd = 1;	
}

int checkSlang(char *slang){
	int length = strlen(slang);
	
	if(length < 2){
		return 0;
	}
	
	for(int i = 0; i < length; i++){
		if(slang[i] == ' '){
			return 0;
		}
	}
	
	return 1;
}

int checkDesc(char desc[]){
	int length = strlen(desc);
	int count, space;
	
	for(int i = 0; i < length; i++){
		if(desc[i] == ' ' && space == 0){
			count++;
			space = 1;
		}
		if(desc[i] != ' '){
			space = 0;
		}
	}
	
	if(count > 1){
		return 1;
	}else{
		return 0;
	}
	
	return 1;
}

Trie *searchData(Trie *parent, char *slang){
	Trie *curr = parent;
	
	for(int i = 0; i < strlen(slang); i++){
		int index = slang[i] - 'a';
		
		if(curr->childNode[index] == 0){
			return 0;	
		}
		
		curr = curr->childNode[index];
	}
	
	return curr;
}

bool unfound(Trie *parent){
	for(int i = 0; i < 26; i++){
		if(parent->childNode[i]){
			return false;
		}
	}
	return true;
}

int j = 1;
void printAll(Trie *parent, char *slang){   
	Trie *curr = parent;   
	char word[100];   
	
	if(curr->stringEnd){   
		printf("%d. %s\n", j++, slang);   
		return;  
	}
	
	for(int i = 0; i < 26; i++){   
		if(curr->childNode[i]){  
			
            strcpy(word, slang);   
            word[strlen(slang)] = i + 'a';   
            word[strlen(slang) + 1] = '\0';   
            printAll(curr->childNode[i], word);    
		}
	}
}

void viewData(Trie *parent, char *slang){   
	char word[100];
	strcpy(word, slang + strlen(slang));   
	printAll(parent, word);  
}

int k = 1;

void printPrefix(Trie *curr, char *prefix, char *word){ 
    if(curr->stringEnd){   
        printf("%d. %s%s\n", k++, prefix, word);
    }
    for(int i = 0; i < 26; ++i){   
        if(curr->childNode[i]){   
            word[strlen(word)] = i + 'a';   
            word[strlen(word) + 1] = '\0';   
            printPrefix(curr->childNode[i], prefix, word);    
            word[strlen(word) - 1] = '\0'; 
        }
    }
}

void viewPrefix(Trie *parent, char *prefix){
    Trie *curr = parent;  
    for(int i = 0; i < strlen(prefix); ++i){
        int index = prefix[i] - 'a';   
        if(!curr->childNode[index]){
            return;  
        }
        curr = curr->childNode[index];
    }
    char word[100];
    word[0] = '\0';  
    printPrefix(curr, prefix, word);
}



int main(){
	parent = createNode();
	
	int action;
	char slang[100], desc[100], search[100], prefix[100];
	
	Trie *searchResult, *searchPrefix;
	
	do{
		system("cls");
		puts("Boogle");
		puts("---------------------------\n");
		
		puts("MENU:");
		puts("1. Release a new slang word");
		puts("2. Search a slang word");
		puts("3. View all slang words starting with a certain prefix word");
		puts("4. View all slang words");
		puts("5. Exit");
		puts("");
		
		do{
			printf("Choose an action: ");
			scanf("%d", &action); getchar();
		} while(action < 1 || action > 5);
		
		switch(action){
			case 1: //input data
					do{
						printf("Input a new slang word [Must be more than 1 characters and contains no space]: ");
						scanf("%[^\n]", slang); getchar();
					}while(checkSlang(slang) != 1);
					
					do{
						printf("Input a new slang word description [Must be more than 2 words]: ");
						scanf("%[^\n]", &desc); getchar();
					}while(checkDesc(desc) != 1);
					
					
					push(parent, slang, desc);
					
					break;
					
			case 2: //search data
					do{
						printf("Input a slang word to be searched [Must be more than 1 characters and contains no space]: ");
						scanf("%s", search); getchar();
					}while(checkSlang(search) != 1);
					
					searchResult = searchData(parent, search);
					
					if(searchResult){
						printf("Slang word    : %s\n", search);
						printf("Description   : %s\n", searchResult->desc);
					}
					else{
						printf("There is no word \"%s\" in the dictionary.\n", search);
					}
					
					break;
					
			case 3: //view with prefix
					printf("\nInput a prefix to be searched: ");
					scanf("%s", prefix); getchar();
					
					searchPrefix = searchData(parent, prefix);
					if(searchPrefix){
						printf("Words staring with \"%s\": \n", prefix);
						viewPrefix(parent, prefix);
					}
					else{
						puts("There is no slang word yet in the dictionary.");
					}
					k = 1;
					break;
					
			case 4: //view all
					if(unfound(parent)){
						puts("There is no slang word yet in the dictionary.");
					}
					else{
						puts("List of all slang words in the dictionary: ");
						viewData(parent, slang);
					} j = 1;
					break;
					
			case 5: //EXIT
					puts("Thank you... Have a nice day :)");
					break;
		}
		
		if(action < 5){
			puts("Press enter to continue...");
		}
		
		getchar();
		
	}while(action != 5);
	
	return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

struct Trie{
    struct Trie* children[26]; //makes space for each alphabet ("a" - "z")
    char* desc; //to store the description in a key. I use a pointer so the description is dynamic
};

struct Trie* createnode(); //creates a trie node
int checkword(char word[]); //checks the validity of a word
int checkdesc(char desc[]); //checks the validity of a description
void insert(struct Trie* root, char word[], char desc[]); //inserts a new word and description to the trie
struct Trie* search(struct Trie* root, char word[]); //searches a word
void dfs(struct Trie* curr, char word[], int depth, int* count); //a depth-first search traversal


int main(){
    struct Trie* root = createnode();
    char word[100]; //word placeholder
    char desc[100]; //description placeholder

	int choice; //option placeholder
    do{ //do while for endless menu looping
    
        system("cls"); //clears console
        puts("1. Release a new slang word");
        puts("2. Search a slang word");
        puts("3. View all slang words starting with a certain prefix word");
        puts("4. View all slang words");
        puts("5. Exit");
        printf("Choice: ");
        scanf("%d", &choice); //for inputting the choice
        getchar();

        system("cls");

        switch(choice){ //switch case for menu
            case 1:{ //if option is 1
            	while(1){
                    printf("Input a new slang word [Must be more than 1 characters and contains no space]: ");
                    scanf("%[^\n]", word); getchar();
                    if(checkword(word)) break; //goes to checkword() function. if it is valid then break
                }
                while(1){
                    printf("Input a new slang word description [Must be more than 1 word]: ");
                    scanf("%[^\n]", desc); getchar();
                    if(checkdesc(desc)) break;//goes to checkdesc() funtion. if it is valid then break
                }
                insert(root, word, desc); //goes to the insert function
                printf("\nPress enter to continue...\n"); getchar(); //getchar() for slight pause
				break;
			}
                
            case 2:{ //if option is 2
            	while(1){
                    printf("Input a slang word to be searched [Must be more than 1 characters and contains no space]: ");
                    scanf("%[^\n]", word); getchar();
                    if(checkword(word)) break; //checking word
                }
                struct Trie* found = search(root, word); //checks if word is available. if there are no matches then returns NULL
                if(found != NULL && found->desc != NULL){ //if found is not NULL and it has a description
                    printf("\nSlang word : %s\n", word);
                    printf("Description	: %s\n", found->desc);
                }else{
                    printf("\nThere is no word \"%s\" in the dictionary.\n", word);
                }
                printf("\nPress enter to continue...\n"); getchar();
				break;
			}
            
            case 3:{ //if option is 3
            	printf("Input a prefix to be searched: ");
                scanf("%s", word); getchar();
                struct Trie* curr = search(root, word); //validates the prefix. if the prefix has no matches, it will be NULL
                if(curr == NULL){ 
                    printf("\nThere is no prefix \"%s\" in the dictionary.\n", word);
                }else{
                    printf("\nWords starting with \"%s\":\n", word);
                    int count = 0;
                    dfs(curr, word, strlen(word), &count); //does DFS traversal from the given prefix
                }
                printf("\nPress enter to continue...\n"); getchar();
				break;
			}
                
            case 4:{ //if option is 4
            	int count = 0; //counter for slangs printed
                char temp[100]; //temporary variable to hold characters as the trie is traversed
                dfs(root, temp, 0, &count); 
                if(count == 0){ //if the counter doesn't go up 
                    printf("\nThere is no slang word yet in the dictionary.\n");
                }else{
                    printf("\nList of all slang words in the dictionary:\n");
                }
                printf("\nPress enter to continue...\n"); getchar();
				break;
			}
            

            case 5:{ //if option is 5
            	printf("Thank you... Have a nice day :)\n");
				break;
			}
               

            default:{ //if option is anything other than 1-5
            	printf("\nInvalid choice. Try again.\n");
                printf("Press enter to continue...\n"); getchar();
				break;
			}
        }

    }while(choice != 5); //it loops as long as the input is not 5

    return 0;
}



struct Trie* createnode(){
    struct Trie* newNode = (struct Trie*)malloc(sizeof(struct Trie));
    for(int i = 0; i < 26; i++) {
        newNode->children[i] = NULL; //all children of a new node is NULL
    }
    newNode->desc = NULL; //sets the description of the initial node to NULL
    return newNode;
}

void insert(struct Trie* root, char word[], char desc[]){
    struct Trie* curr = root;
    int index;
    for(int i = 0; word[i] != '\0'; i++){ //loops until the end of the word
        index = word[i] - 'a'; //converts a character into an index
        if(index < 0 || index >= 26){ 
			return;//if not in the range of "a" - "z"
		} 
        if(curr->children[index] == NULL) { //if the current key is empty, create a node
            curr->children[index] = createnode(); 
        }
        curr = curr->children[index]; //passes the curr title into the child
    }
    
    if(curr->desc != NULL){ //in here, the curr is the end of the word. if it has a description then it removes the old one and replaces it
        free(curr->desc);
        printf("\nSuccessfully updated a slang word.\n");
    }else{ //if it's a new word and it not yet has a description
        printf("\nSuccessfully released new slang word.\n");
    }
    
    curr->desc = (char*)malloc(strlen(desc) + 1); //allocates needed memory to insert the description 
    strcpy(curr->desc, desc); //puts the description in the current node
}

//specific searching
struct Trie* search(struct Trie* root, char word[]){
    struct Trie* curr = root;
    int index;
    for(int i = 0; word[i] != '\0'; i++){ //loops untilthe end of the searched word
        index = word[i] - 'a';
        if(index < 0 || index >= 26){
			return NULL; //if word[index] is not an alphabet ranging from "a" to "z"
		}
        if(curr->children[index] == NULL){
			return NULL; //if the current word's child is NULL
		}
        curr = curr->children[index]; //passes curr to child
    }
    return curr;
}

//for checking slang word
int checkword(char word[]){
    int i, len = strlen(word);
    if(len <= 1){
		return 0; //if the length of the word is less or equal to one
	}
    for(i = 0; i < len; i++){
        if(word[i] == ' '){
			return 0; //if the word contains space, then return 0
		}
    }
    return 1;
}


//for checking description
int checkdesc(char desc[]){
    int len = strlen(desc), spaces = 0; //spaces is a flag 
    for(int i = 0; i < len; i++) {
        if(desc[i] == ' ') spaces++; //if a space is detected, raises the flag
    }
    return spaces >= 1; //if the description contains equal to or more than one space, returns 1. else 0.
}

//depth first search
void dfs(struct Trie* curr, char word[], int depth, int* count){
    if(curr == NULL) return; //if the current node is null then return
    if(curr->desc != NULL){ //if current node has a description (descriptions are placed in the end of the word)
        word[depth] = '\0'; //terminates the word once printed
        (*count)++; //increases the counter for each word printed
        printf("%d. %s\n", *count, word); //print words that has a description at the end of it
    }
    for(int i = 0; i < 26; i++){ //loops through all characters
        if(curr->children[i] != NULL){ //if there is a valid path
            word[depth] = 'a' + i; //ASCII of 'a'(97) + i
            dfs(curr->children[i], word, depth + 1, count);//continues to the next child
        }
    }
}


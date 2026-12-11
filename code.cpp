#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct Node{
    char data;
    char ket[2800];
    struct Node* child[26];
    int isLeaf;
};

struct Node* createNode(char data){
    struct Node* newNode=(struct Node*)malloc(sizeof(struct Node));
    for(int i=0;i<26;i++){
        newNode->child[i]=NULL;
    }
    newNode->data=data;
    newNode->ket[0]='\0';
    newNode->isLeaf=0;
    return newNode;
}

struct Node* insert(struct Node* root,char* data,char* ket){
    struct Node* temp=root;
    for(int i=0;data[i]!='\0';i++){
        int idx=data[i]-'a';
        if(temp->child[idx]==NULL){
            temp->child[idx]=createNode(data[i]);
        }
        temp=temp->child[idx];
    }
    if(temp->isLeaf){
        printf("Successfully updated a slang word.\n");
    } else {
        printf("Successfully released new slang word.\n");
    }
    temp->isLeaf=1;
    strcpy(temp->ket,ket);
    return root;
}

struct Node* search(struct Node* root,char* data){
    struct Node* temp=root;
    for(int i=0;data[i]!='\0';i++){
        int idx=data[i]-'a';
        if(temp->child[idx]==NULL){
            return NULL;
        }
        temp=temp->child[idx];
    }
    if(temp!=NULL&&temp->isLeaf==1){
        return temp;
    }
    return NULL;
}

int count=1;

void printAll(struct Node* curr,char* buffer,int lenn){
    if(curr->isLeaf==1){
        buffer[lenn]='\0';
        printf("%d. %s\n",count++,buffer);
    }
    for(int i=0;i<26;i++){
        if(curr->child[i]!=NULL){
            buffer[lenn]=i+'a';
            printAll(curr->child[i],buffer,lenn+1);
        }
    }
}

void printPref(struct Node* root,char* huruf){
    struct Node* curr=root;
    for(int i=0;huruf[i]!='\0';i++){
        int idx=huruf[i]-'a';
        if(curr->child[idx]==NULL){
            printf("\nThere is no prefix \"%s\" in the dictionary.",huruf);
            return;
        }
        curr=curr->child[idx];
    }
    printf("\nWords starts with \"%s\":\n",huruf);
    char buffer[1200];
    strcpy(buffer,huruf);
    count=1;
    printAll(curr,buffer,strlen(huruf));
}

void viewAll(struct Node* curr,char* buffer,int lenn,int* printed){
    if(curr->isLeaf){
        buffer[lenn]='\0';
        if(*printed==0){
            printf("\nList of all slang words in the dictionary:\n");
        }
        printf("%d. %s\n",++(*printed),buffer);
    }
    for(int i=0;i<26;i++){
        if(curr->child[i]!=NULL){
            buffer[lenn]=i+'a';
            viewAll(curr->child[i],buffer,lenn+1,printed);
        }
    }
}

int main(){
    struct Node* root=createNode('\0');

    while(1){
        printf("1. Release a new slang word\n");
        printf("2. Search a slang word\n");
        printf("3. View all slang words starting with a certain prefix word\n");
        printf("4. View all slang words\n");
        printf("5. Exit\n");
        printf("Choose menu: ");

        char input[20];
        scanf("%s", input); getchar();

        int valid = 1;
        for(int i=0; input[i] != '\0'; i++){
            if(input[i] < '0' || input[i] > '9'){
                valid = 0;
                break;
            }
        }
        if(!valid){
            printf("Invalid input, please enter a number (1-5).\n\n");
            continue;
        }

        int menuChoice = atoi(input);
        if(menuChoice < 1 || menuChoice > 5){
            printf("Menu not available, please choose 1-5.\n\n");
            continue;
        }

        if(menuChoice==1){
            char kata[1200],ket[2800];
            int valid=0;
            while(1){
                printf("Input a new slang word [Must be more than 1 characters and contains no space]: ");
                scanf("%[^\n]",kata);
                getchar();
                int len=strlen(kata);
                valid=1;
                if(len<=1){
                    valid=0;
                }
                for(int i=0;i<len;i++){
                    if(kata[i]==' '){
                        valid=0;
                        break;
                    }
                }
                if(valid) break;
            }

            int validz=0;
            while(1){
                printf("Input a new slang word description [Must be more than 1 word]: ");
                scanf("%[^\n]",ket);
                getchar();
                int len=strlen(ket);
                int kataCount=0;
                int inWord=0;
                for(int i=0;i<len;i++){
                    if(ket[i]!=' ' && inWord==0){
                        kataCount++;
                        inWord=1;
                    } else if(ket[i]==' '){
                        inWord=0;
                    }
                }
                if(kataCount > 1){ 
                    validz=1;
                } else {
                    validz=0;
                }
                if(validz) break;
            }

            printf("\n");
            root=insert(root,kata,ket);
            printf("Press enter to continue...");
            getchar();
            system("cls");
        }

        else if(menuChoice==2){
            char kata[1200];
            int valid=0;
            while(1){
                printf("Input a slang word to be searched [Must be more than 1 characters and contains no space]: ");
                scanf("%[^\n]",kata);
                getchar();
                int len=strlen(kata);
                valid=1;
                if(len<=1){
                    valid=0;
                }
                for(int i=0;i<len;i++){
                    if(kata[i]==' '){
                        valid=0;
                        break;
                    }
                }
                if(valid) break;
            }

            struct Node* hasil=search(root,kata);
            if(hasil==NULL){
                printf("\nThere is no word \"%s\" in the dictionary.\n",kata);
            } else {
                printf("\nSlang word  : %s\n",kata);
                printf("Description : %s\n\n",hasil->ket);
            }
            printf("Press enter to continue...");
            getchar();
            system("cls");
        }

        else if(menuChoice==3){
            char pref[1200];
            int valid=0;
            while(1){
                printf("Input a prefix to be searched: ");
                scanf("%[^\n]",pref);
                getchar();
                int len=strlen(pref);
                valid=1;
                if(len<1){
                    valid=0;
                }
                for(int i=0;i<len;i++){
                    if(pref[i]==' '){
                        valid=0;
                        break;
                    }
                }
                if(valid) break;
            }
            printPref(root,pref);
            printf("\nPress enter to continue...");
            getchar();
            system("cls");
        }

        else if(menuChoice==4){
            char buffer[2800];
            int printed=0;
            viewAll(root,buffer,0,&printed);
            if(printed==0){
                printf("\nThere is no slang word yet in the dictionary.");
            }
            printf("\nPress enter to continue...");
            getchar();
            system("cls");
        }

        else if(menuChoice==5){
            printf("Thank you... Have a nice day :)\n");
            break;
        }
    }
    return 0;
}


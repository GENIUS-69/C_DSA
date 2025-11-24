#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORD_SIZE 50
#define SYN_SIZE 50

typedef struct SynNode
{
    char synonym[SYN_SIZE];
    struct SynNode *next;
} SynNode;

typedef struct DictNode
{
    char word[WORD_SIZE];
    SynNode *synonyms;
    struct DictNode *left;
    struct DictNode *right;
} DictNode;

DictNode *insertWord(DictNode *root, char word[], char synonyms[][SYN_SIZE], int count);
DictNode *searchWord(DictNode *root, char word[]);
void displayDictionary(DictNode *root);
DictNode *deleteWord(DictNode *root, char word[]);
void freeDictionary(DictNode *root);
SynNode *insertSynonyms(SynNode *head, char synonyms[][SYN_SIZE], int count);
void displaySynonyms(SynNode *head);
DictNode *findMin(DictNode *node);

DictNode *createDictNode(char word[], char synonyms[][SYN_SIZE], int count)
{
    DictNode *newNode = (DictNode *)malloc(sizeof(DictNode));
    strcpy(newNode->word, word);
    newNode->left = newNode->right = NULL;
    newNode->synonyms = NULL;
    newNode->synonyms = insertSynonyms(newNode->synonyms, synonyms, count);
    return newNode;
}

SynNode *insertSynonyms(SynNode *head, char synonyms[][SYN_SIZE], int count)
{
    for (int i = 0; i < count; i++)
    {
        SynNode *newNode = (SynNode *)malloc(sizeof(SynNode));
        strcpy(newNode->synonym, synonyms[i]);
        newNode->next = NULL;

        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            SynNode *temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newNode;
        }
    }
    return head;
}

DictNode *insertWord(DictNode *root, char word[], char synonyms[][SYN_SIZE], int count)
{
    if (root == NULL)
    {
        return createDictNode(word, synonyms, count);
    }

    int cmp = strcmp(word, root->word);
    if (cmp < 0)
    {
        root->left = insertWord(root->left, word, synonyms, count);
    }
    else if (cmp > 0)
    {
        root->right = insertWord(root->right, word, synonyms, count);
    }
    else
    {
        printf("Word already exists. Adding synonyms to existing word.\n");
        root->synonyms = insertSynonyms(root->synonyms, synonyms, count);
    }

    return root;
}

DictNode *searchWord(DictNode *root, char word[])
{
    if (root == NULL)
        return NULL;

    int cmp = strcmp(word, root->word);
    if (cmp == 0)
        return root;
    else if (cmp < 0)
        return searchWord(root->left, word);
    else
        return searchWord(root->right, word);
}

void displayDictionary(DictNode *root)
{
    if (root == NULL)
        return;
    displayDictionary(root->left);
    printf("\nWord: %s\nSynonyms: ", root->word);
    displaySynonyms(root->synonyms);
    displayDictionary(root->right);
}

void displaySynonyms(SynNode *head)
{
    SynNode *temp = head;
    while (temp != NULL)
    {
        printf("%s", temp->synonym);
        if (temp->next != NULL)
            printf(", ");
        temp = temp->next;
    }
    printf("\n");
}

DictNode *findMin(DictNode *node)
{
    while (node->left != NULL)
        node = node->left;
    return node;
}

DictNode *deleteWord(DictNode *root, char word[])
{
    if (root == NULL)
        return root;

    int cmp = strcmp(word, root->word);
    if (cmp < 0)
    {
        root->left = deleteWord(root->left, word);
    }
    else if (cmp > 0)
    {
        root->right = deleteWord(root->right, word);
    }
    else
    {
        if (root->left == NULL)
        {
            DictNode *temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL)
        {
            DictNode *temp = root->left;
            free(root);
            return temp;
        }
        else
        {
            DictNode *temp = findMin(root->right);
            strcpy(root->word, temp->word);
            root->synonyms = temp->synonyms; // Move synonyms too
            root->right = deleteWord(root->right, temp->word);
        }
    }
    return root;
}

void freeDictionary(DictNode *root)
{
    if (root == NULL)
        return;
    freeDictionary(root->left);
    freeDictionary(root->right);

    SynNode *syn = root->synonyms;
    while (syn != NULL)
    {
        SynNode *temp = syn;
        syn = syn->next;
        free(temp);
    }

    free(root);
}

int main()
{
    DictNode *dictionary = NULL;
    int choice;

    do
    {
        printf("\n===== Dictionary with Synonyms (BST + Linked List) =====\n");
        printf("1. Insert Word\n");
        printf("2. Search Word\n");
        printf("3. Display Dictionary\n");
        printf("4. Delete Word\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear input buffer

        if (choice == 1)
        {
            char word[WORD_SIZE];
            int count;
            char synonyms[10][SYN_SIZE]; // max 10 synonyms per insert

            printf("Enter the word: ");
            fgets(word, WORD_SIZE, stdin);
            word[strcspn(word, "\n")] = '\0'; // remove newline

            printf("How many synonyms to add? ");
            scanf("%d", &count);
            getchar();

            for (int i = 0; i < count; i++)
            {
                printf("Enter synonym %d: ", i + 1);
                fgets(synonyms[i], SYN_SIZE, stdin);
                synonyms[i][strcspn(synonyms[i], "\n")] = '\0';
            }

            dictionary = insertWord(dictionary, word, synonyms, count);
        }
        else if (choice == 2)
        {
            char word[WORD_SIZE];
            printf("Enter word to search: ");
            fgets(word, WORD_SIZE, stdin);
            word[strcspn(word, "\n")] = '\0';

            DictNode *found = searchWord(dictionary, word);
            if (found != NULL)
            {
                printf("\nWord Found: %s\nSynonyms: ", found->word);
                displaySynonyms(found->synonyms);
            }
            else
            {
                printf("Word not found in dictionary.\n");
            }
        }
        else if (choice == 3)
        {
            printf("\n----- Dictionary (A-Z) -----\n");
            displayDictionary(dictionary);
        }
        else if (choice == 4)
        {
            char word[WORD_SIZE];
            printf("Enter word to delete: ");
            fgets(word, WORD_SIZE, stdin);
            word[strcspn(word, "\n")] = '\0';

            dictionary = deleteWord(dictionary, word);
            printf("Word deleted if it existed.\n");
        }

    } while (choice != 5);

    freeDictionary(dictionary);
    printf("Exiting... All memory freed.\n");

    return 0;
}

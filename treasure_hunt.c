#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEAMS 50
#define MAX_HINTS 3

// =====================================================
// CLUE - LINKED LIST
// =====================================================

typedef struct clue {
    int clueID;
    char question[100];
    char answer[50];
    int points;
    struct clue *next;
} clue;

clue *head = NULL;


// Create clue
clue* createClue(int id, char question[], char answer[], int points) {

    clue *newClue;

    newClue = (clue*)malloc(sizeof(clue));

    if(newClue == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    newClue->clueID = id;
    strcpy(newClue->question, question);
    strcpy(newClue->answer, answer);
    newClue->points = points;
    newClue->next = NULL;

    return newClue;
}


// Insert clue
void insertClue(int id, char question[], char answer[], int points) {

    clue *newClue = createClue(id, question, answer, points);

    if(newClue == NULL)
        return;

    if(head == NULL) {

        head = newClue;

    } else {

        clue *temp = head;

        while(temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newClue;
    }
}


// Delete clue
void deleteClue(int id) {

    clue *temp = head;
    clue *prev = NULL;

    if(head == NULL) {
        printf("\nNo clues available!\n");
        return;
    }

    if(head->clueID == id) {

        head = head->next;
        free(temp);

        printf("\nClue deleted successfully!\n");
        return;
    }

    while(temp != NULL && temp->clueID != id) {

        prev = temp;
        temp = temp->next;
    }

    if(temp == NULL) {

        printf("\nClue not found!\n");
        return;
    }

    prev->next = temp->next;
    free(temp);

    printf("\nClue deleted successfully!\n");
}


// Search clue
void searchClue(int id) {

    clue *temp = head;

    while(temp != NULL) {

        if(temp->clueID == id) {

            printf("\nClue ID: %d\n", temp->clueID);
            printf("Question: %s\n", temp->question);
            printf("Points: %d\n", temp->points);

            return;
        }

        temp = temp->next;
    }

    printf("\nClue not found!\n");
}


// Display clues
void displayClue() {

    clue *temp = head;

    if(head == NULL) {

        printf("\nNo clues available!\n");
        return;
    }

    printf("\n========== CLUE LIST ==========\n");

    while(temp != NULL) {

        printf("\nClue ID: %d", temp->clueID);
        printf("\nQuestion: %s", temp->question);
        printf("\nPoints: %d\n", temp->points);

        temp = temp->next;
    }
}


// Sort clues according to points
void sortClues() {

    clue *i;
    clue *j;

    int tempID;
    int tempPoints;

    char tempQuestion[100];
    char tempAnswer[50];

    if(head == NULL) {

        printf("\nNo clues available!\n");
        return;
    }

    for(i = head; i != NULL; i = i->next) {

        for(j = i->next; j != NULL; j = j->next) {

            if(i->points < j->points) {

                tempID = i->clueID;
                i->clueID = j->clueID;
                j->clueID = tempID;

                tempPoints = i->points;
                i->points = j->points;
                j->points = tempPoints;

                strcpy(tempQuestion, i->question);
                strcpy(i->question, j->question);
                strcpy(j->question, tempQuestion);

                strcpy(tempAnswer, i->answer);
                strcpy(i->answer, j->answer);
                strcpy(j->answer, tempAnswer);
            }
        }
    }

    printf("\nClues sorted according to points!\n");
}


// Find clue
clue* findClue(int id) {

    clue *temp = head;

    while(temp != NULL) {

        if(temp->clueID == id)
            return temp;

        temp = temp->next;
    }

    return NULL;
}


// =====================================================
// TEAM - QUEUE
// =====================================================

typedef struct team {

    int teamID;
    char teamName[50];
    int score;

} team;

team queue[MAX_TEAMS];

int front = -1;
int rear = -1;


// Register team
void registerTeam() {

    if(rear == MAX_TEAMS - 1) {

        printf("\nQueue is full!\n");
        return;
    }

    team newTeam;

    printf("\nEnter Team ID: ");
    scanf("%d", &newTeam.teamID);

    printf("Enter Team Name: ");
    scanf(" %[^\n]", newTeam.teamName);

    newTeam.score = 0;

    if(front == -1)
        front = 0;

    rear++;

    queue[rear] = newTeam;

    printf("\nTeam registered successfully!\n");
}


// Display teams
void displayTeams() {

    int i;

    if(front == -1 || front > rear) {

        printf("\nNo teams registered!\n");
        return;
    }

    printf("\n========== REGISTERED TEAMS ==========\n");

    for(i = front; i <= rear; i++) {

        printf("\nTeam ID: %d", queue[i].teamID);
        printf("\nTeam Name: %s", queue[i].teamName);
        printf("\nScore: %d\n", queue[i].score);
    }
}


// Search team
int searchTeam(int id) {

    int i;

    for(i = front; i <= rear; i++) {

        if(queue[i].teamID == id)
            return i;
    }

    return -1;
}


// Sort teams according to score
void sortTeams() {

    int i, j;

    team temp;

    if(front == -1 || front > rear) {

        printf("\nNo teams available!\n");
        return;
    }

    for(i = front; i <= rear; i++) {

        for(j = i + 1; j <= rear; j++) {

            if(queue[i].score < queue[j].score) {

                temp = queue[i];
                queue[i] = queue[j];
                queue[j] = temp;
            }
        }
    }

    printf("\n========== LEADERBOARD ==========\n");

    for(i = front; i <= rear; i++) {

        printf("%d. %s - %d points\n",
               i - front + 1,
               queue[i].teamName,
               queue[i].score);
    }
}


// =====================================================
// STACK - PREVIOUS CLUES
// =====================================================

int clueStack[MAX_TEAMS];
int top = -1;


// Push
void push(int id) {

    if(top == MAX_TEAMS - 1) {

        printf("\nStack is full!\n");
        return;
    }

    top++;

    clueStack[top] = id;
}


// Pop
int pop() {

    if(top == -1)
        return -1;

    return clueStack[top--];
}


// Display stack
void displayStack() {

    int i;

    if(top == -1) {

        printf("\nNo previous clues!\n");
        return;
    }

    printf("\n========== PREVIOUS CLUES ==========\n");

    for(i = top; i >= 0; i--) {

        printf("Clue ID: %d\n", clueStack[i]);
    }
}


// =====================================================
// HINT SYSTEM
// =====================================================

// Gives a different hint based on hint number
void giveHint(clue *currentClue, int *hintCount, int *score) {

    if(*hintCount >= MAX_HINTS) {

        printf("\nNo more hints available for this clue!\n");
        return;
    }

    (*hintCount)++;

    if(*hintCount == 1) {

        printf("\nHINT 1: The answer starts with '%c'\n",
               currentClue->answer[0]);

        *score -= 2;
    }

    else if(*hintCount == 2) {

        printf("\nHINT 2: The answer has %lu letters.\n",
               strlen(currentClue->answer));

        *score -= 3;
    }

    else if(*hintCount == 3) {

        printf("\nHINT 3: Think carefully about the question!\n");

        *score -= 5;
    }

    if(*score < 0)
        *score = 0;

    printf("Hint penalty applied.\n");
}


// =====================================================
// TREASURE HUNT
// =====================================================

void startHunt() {

    int teamID;
    int index;

    clue *currentClue;

    char input[100];

    int hintCount = 0;

    if(front == -1 || front > rear) {

        printf("\nNo teams registered!\n");
        return;
    }

    if(head == NULL) {

        printf("\nNo clues available!\n");
        return;
    }

    printf("\nEnter Team ID to start hunt: ");
    scanf("%d", &teamID);

    index = searchTeam(teamID);

    if(index == -1) {

        printf("\nTeam not found!\n");
        return;
    }

    currentClue = head;

    top = -1;

    printf("\n====================================\n");
    printf("          TREASURE HUNT STARTED\n");
    printf("====================================\n");

    while(currentClue != NULL) {

        printf("\n------------------------------------\n");

        printf("Clue ID: %d\n", currentClue->clueID);

        printf("Question: %s\n", currentClue->question);

        printf("Points: %d\n", currentClue->points);

        printf("------------------------------------\n");

        printf("\n1. Submit Answer");
        printf("\n2. Get Hint");
        printf("\n3. Go to Previous Clue");
        printf("\n4. Exit Hunt");

        printf("\n\nEnter choice OR directly type your answer: ");

        scanf(" %[^\n]", input);


        // =================================================
        // OPTION 1 - SUBMIT ANSWER
        // =================================================

        if(strcmp(input, "1") == 0) {

            char userAnswer[100];

            printf("\nEnter your answer: ");

            scanf(" %[^\n]", userAnswer);

            if(strcmp(userAnswer, currentClue->answer) == 0) {

                printf("\nCorrect answer!\n");

                queue[index].score += currentClue->points;

                printf("You earned %d points!\n",
                       currentClue->points);

                // Store current clue in stack
                push(currentClue->clueID);

                currentClue = currentClue->next;

                // Reset hints for new clue
                hintCount = 0;
            }

            else {

                printf("\nWrong answer!\n");
                printf("Try again.\n");
            }
        }


        // =================================================
        // OPTION 2 - HINT
        // =================================================

        else if(strcmp(input, "2") == 0) {

            giveHint(currentClue,
                     &hintCount,
                     &queue[index].score);
        }


        // =================================================
        // OPTION 3 - PREVIOUS CLUE
        // =================================================

        else if(strcmp(input, "3") == 0) {

            if(top == -1) {

                printf("\nNo previous clue available!\n");
            }

            else {

                int previousID;

                previousID = pop();

                currentClue = findClue(previousID);

                hintCount = 0;

                printf("\nGoing back to previous clue...\n");

                printf("Clue ID: %d\n",
                       currentClue->clueID);
            }
        }


        // =================================================
        // OPTION 4 - EXIT
        // =================================================

        else if(strcmp(input, "4") == 0) {

            printf("\nExiting treasure hunt...\n");

            printf("Current Score: %d\n",
                   queue[index].score);

            return;
        }


        // =================================================
        // DIRECT ANSWER
        // =================================================

        else {

            if(strcmp(input, currentClue->answer) == 0) {

                printf("\nCorrect answer!\n");

                queue[index].score += currentClue->points;

                printf("You earned %d points!\n",
                       currentClue->points);

                push(currentClue->clueID);

                currentClue = currentClue->next;

                hintCount = 0;
            }

            else {

                printf("\nWrong answer!\n");
                printf("Try again.\n");
            }
        }
    }


    // =====================================================
    // TREASURE FOUND
    // =====================================================

    printf("\n====================================\n");
    printf("           TREASURE FOUND!\n");
    printf("====================================\n");

    printf("Team: %s\n",
           queue[index].teamName);

    printf("Final Score: %d\n",
           queue[index].score);

    printf("Congratulations!\n");
}


// =====================================================
// MAIN
// =====================================================

int main() {

    int choice;

    int id;
    int points;

    int teamID;
    int index;

    char question[100];
    char answer[50];


    // =====================================================
    // SAMPLE CLUES
    // =====================================================

    insertClue(
        1,
        "I have keys but no locks. I have space but no room. What am I?",
        "keyboard",
        10
    );

    insertClue(
        2,
        "I am full of holes but I can hold water. What am I?",
        "sponge",
        10
    );

    insertClue(
        3,
        "What has hands but cannot clap?",
        "clock",
        15
    );

    insertClue(
        4,
        "I have a face and two hands but no arms or legs. What am I?",
        "clock",
        20
    );


    // =====================================================
    // MAIN MENU
    // =====================================================

    do {

        printf("\n\n========================================\n");
        printf("       TREASURE HUNT MANAGEMENT\n");
        printf("========================================\n");

        printf("\n1. Register Team");
        printf("\n2. Display Teams");

        printf("\n\n--- CLUE MANAGEMENT ---");

        printf("\n3. Add Clue");
        printf("\n4. Delete Clue");
        printf("\n5. Search Clue");
        printf("\n6. Display Clues");
        printf("\n7. Sort Clues");

        printf("\n\n--- HUNT ---");

        printf("\n8. Start Treasure Hunt");

        printf("\n\n--- TEAM MANAGEMENT ---");

        printf("\n9. Search Team");
        printf("\n10. Sort Teams by Score");

        printf("\n\n11. Exit");

        printf("\n\nEnter your choice: ");

        scanf("%d", &choice);


        switch(choice) {

            // =============================================
            // REGISTER TEAM
            // =============================================

            case 1:

                registerTeam();

                break;


            // =============================================
            // DISPLAY TEAMS
            // =============================================

            case 2:

                displayTeams();

                break;


            // =============================================
            // ADD CLUE
            // =============================================

            case 3:
                printf("\nEnter Clue ID: ");
                scanf("%d", &id);

                printf("Enter Question: ");
                scanf(" %[^\n]", question);

                printf("Enter Answer: ");
                scanf(" %[^\n]", answer);

                printf("Enter Points: ");
                scanf("%d", &points);

                insertClue(id, question, answer, points);

                printf("\nClue added successfully!\n");

                break;
        

    

            // =============================================
            // DELETE CLUE
            // =============================================

            case 4:

                printf("\nEnter Clue ID to delete: ");
                scanf("%d", &id);

                deleteClue(id);

                break;


            // =============================================
            // SEARCH CLUE
            // =============================================

            case 5:

                printf("\nEnter Clue ID to search: ");
                scanf("%d", &id);

                searchClue(id);

                break;


            // =============================================
            // DISPLAY CLUES
            // =============================================

            case 6:

                displayClue();

                break;


            // =============================================
            // SORT CLUES
            // =============================================

            case 7:

                sortClues();

                displayClue();

                break;


            // =============================================
            // START HUNT
            // =============================================

            case 8:

                startHunt();

                break;


            // =============================================
            // SEARCH TEAM
            // =============================================

            case 9:

                printf("\nEnter Team ID to search: ");

                scanf("%d", &teamID);

                index = searchTeam(teamID);

                if(index == -1) {

                    printf("\nTeam not found!\n");

                }

                else {

                    printf("\nTeam found!\n");

                    printf("Team ID: %d\n",
                           queue[index].teamID);

                    printf("Team Name: %s\n",
                           queue[index].teamName);

                    printf("Score: %d\n",
                           queue[index].score);
                }

                break;


            // =============================================
            // SORT TEAMS
            // =============================================

            case 10:

                sortTeams();

                break;


            // =============================================
            // EXIT
            // =============================================

            case 11:

                printf("\nThank you for using Treasure Hunt!\n");

                break;


            default:

                printf("\nInvalid choice!\n");
        }

    } while(choice != 11);


    return 0;
}
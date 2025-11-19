#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINNING_SCORE 5

// laver mine former
typedef enum {
    ROCK = 0,
    LIZARD = 1,
    SPOCK = 2,
    SCISSORS = 3,
    PAPER = 4 
    
} Shape;

// Opretter enum for resultater
typedef enum {
    TIE = 0,
    PLAYER_WINS = 1,
    AGENT_WINS = 2
} GameResult;

// og enum for menu valg
typedef enum {
    MENU_INVALID = -1,
    MENU_SINGLE_PLAYER = 1,
    MENU_EXIT = 2
} MenuChoice;

// alle mine prototyper
void showMenu();
MenuChoice getMenuChoice();
void playGame();
Shape getPlayerShape();
Shape getAgentShape();
GameResult determineWinner(Shape playerShape, Shape agentShape);
void printShapes();
void printResult(Shape playerShape, Shape agentShape, GameResult winner, int playerScore, int agentScore);
const char* getShapeEmoji(Shape shape);
const char* getShapeName(Shape shape);

int main() {
    //bruger seed til random tid
    srand(time(NULL));
    
    //kører løkken til der breakes ved en vinder fundet
    while (1) {
        showMenu();
        MenuChoice choice = getMenuChoice();
        
        if (choice == MENU_SINGLE_PLAYER) {
            playGame();
            break; // Slutter spillet når gameplay er færdig og der er fundet vinder
        } else if (choice == MENU_EXIT) {
            printf("Goodbye! 👋\n");
            break;
        } else {
            printf("❌ Invalid choice. Please try again.\n\n");
        }
    }
    
    return 0;
}

void showMenu() {
    //printer den menu der vises
    printf("Welcome to 🪨  🦎  🖖  ✂️  🗒️ !\n");
    printf("(s) Single player\n");
    printf("(e) Exit\n");
    printf("Select an item: ");
}

MenuChoice getMenuChoice() {
    char choice;
    //får input fra standard terminal
    scanf(" %c", &choice);
    
    // når inputtet ikke er newline
    while (getchar() != '\n');
    
    if (choice == 's' || choice == 'S') {
        return MENU_SINGLE_PLAYER;
    } else if (choice == 'e' || choice == 'E') {
        return MENU_EXIT;
    } else {
        return MENU_INVALID;
    }
}

void playGame() {
    printf("Starting game 🎉\n\n");
    
    //starter uden point
    int playerScore = 0;
    int agentScore = 0;
    
    //indtil nogen har vundet
    while (playerScore < WINNING_SCORE && agentScore < WINNING_SCORE) {
        //kald funktion for at få spiller shape
        Shape playerShape = getPlayerShape();
        if (playerShape == -1) continue; // så er der indtastet invalid input og de skal prøve igen
        
        //få agentshape
        Shape agentShape = getAgentShape();
        //definerer vinder af spil til winner enum
        GameResult winner = determineWinner(playerShape, agentShape);
        
        // updater score
        if (winner == PLAYER_WINS) {
            playerScore++;
        } else if (winner == AGENT_WINS) {
            agentScore++;
        }
        
        //printer resultat
        printResult(playerShape, agentShape, winner, playerScore, agentScore);
        printf("\n");
    }
    
    // skriver endelig vinder
    if (playerScore >= WINNING_SCORE) {
        printf("👫 Player won!\n");
    } else {
        printf("🤖 Agent won!\n");
    }
}

Shape getPlayerShape() {
    //printer valg
    printShapes();
    
    int shape;
    //ændrer hvad der står på lokation af shape
    int result = scanf("%d", &shape);
    
    // sletter input buffer
    while (getchar() != '\n');
    
    if (result != 1 || shape < 0 || shape > 4) {
        printf("❌ Shape key %d does not exist. Try again.\n\n", shape);
        return -1;
    }
    //returnerer valgte shape ud fra enum shape
    return (Shape)shape;
}

Shape getAgentShape() {
    //får random valg
    return (Shape)(rand() % 5);
}

GameResult determineWinner(Shape playerShape, Shape agentShape) {
    if (playerShape == agentShape) {
        return TIE;
    }
    // spillerens vinder conditions ud fra cirkel med vindere
    if (agentShape-playerShape==-4||agentShape-playerShape==-2||agentShape-playerShape==1||agentShape-playerShape==3) {
        return PLAYER_WINS;
    } else {
        return AGENT_WINS;
    }
}

void printShapes() {
    printf("Select a shape:\n");
    printf("0🪨  || 1🦎  || 2🖖  || 3✂️  || 4🗒️: ");
}

void printResult(Shape playerShape, Shape agentShape, GameResult winner, int playerScore, int agentScore) {
    //Printer resultater og agentvalg samt hvem vandt runden
    printf("Agent: %d\n", agentShape);

    printf("Player chose: %s %s\n", getShapeName(playerShape), getShapeEmoji(playerShape));
    printf("Agent chose:  %s %s\n", getShapeName(agentShape), getShapeEmoji(agentShape));

    if (winner == PLAYER_WINS) {
        printf("🎉 Player wins this round!\n");
    } else if (winner == AGENT_WINS) {
        printf("🤖 Agent wins this round!\n");
    } else {
        printf("⚖️ It's a tie!\n");
    }

    printf("👫:🤖  %d:%d\n", playerScore, agentScore);
}

const char* getShapeEmoji(Shape shape) {
    //bruger switch statement til at få emoji
    switch (shape) {
        case ROCK: return "🪨";
        case LIZARD: return "🦎";
        case SCISSORS: return "✂️";
        case PAPER: return "🗒️";
        case SPOCK: return "🖖";
        default: return "❓";
    }
}

const char* getShapeName(Shape shape) {
    //bruger switch statement til at få navn
    switch (shape) {
        case ROCK: return "Rock";
        case LIZARD: return "Lizard";
        case SCISSORS: return "Scissors";
        case PAPER: return "Paper";
        case SPOCK: return "Spock";
        default: return "Unknown";
    }
}
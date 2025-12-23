#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "cs50.h"

// Name: Farhana Zaman ID : 60819162, Last Digit: 2, therefore building for 3 rounds
//Extension-1, implemented a look up table instead of repeated if-else chaining which looks up a combination of inputs result in a win/lose/draw for player 1
//Extension-2, implemented a RPS-7 game alongside RPS-5 from https://www.umop.com/rps7.htm, the gestures and names were taken from the website

// prints line for easy console readabilty
void print_line(){
    printf("-----------------------------------------------------\n");
}

//prompts input from user about which RPS they want to play, 5 or 7
int rps_number(){
    printf("Which number of RPS you want to play? (5 or 7) \n");
    int gesture_count;
    //do while loop to ensure user inputs only 5 or 7
    do{
        gesture_count=get_int("Enter Number: ");
        if(gesture_count!=5 && gesture_count !=7){
            printf("\nInvalid Input, Enter 5 or 7\n");
        }
    }
    while(gesture_count!=5 && gesture_count !=7);
    print_line();
    return gesture_count;

    //returns 5/7
}


//allows user to pick mode
int mode_select(){
    //displays messages informing user about 3 modes
    printf("Mode: \n");
    printf("1. Human Vs Human\n");
    printf("2. Human Vs Computer\n");
    printf("3. Computer Vs Computer\n\n");

    int mode_no;
    //do-while loop to ensure user picks within 1,2, or 3.
    //if not picked then the loop prompts the user to pick again
    do{
        mode_no = get_int("Enter your choice: ");
        if (mode_no>3 || mode_no<1){
            printf("Invalid Choice, Enter 1,2, or 3\n");
        }
    }
    while (mode_no>3 || mode_no<1);
    print_line();
    return mode_no;

    //returns 1/2/3
}

//allows human player to pick gesture/sign
int player_input(int gesture_count){
    int choice;
    printf("Select your gesture: \n");
    if(gesture_count==5){
        printf("0. Rock, 1. Paper, 2. Scissors, 3. Spock, 4. Lizard\n\n");
        //do-while loop to ensure that the player picks within 0 to 4
        // user prompted again if input entered wrong once, just like mode select
        do{
            choice = get_int("Enter your choice: ");
            if (choice<0 || choice>4){
                printf("\nInvalid Choice, Enter 0,1,2,3,or 4\n");
            }
        }
        while (choice<0 || choice>4);
        return choice;

        //returns 0/1/2/3/4
    }
    else{
        printf("0. Rock, 1. Water, 2. Air, 3. Paper, 4. Sponge, 5 .Scissors, 6. Fire\n\n");
        //do-while loop to ensure that the player picks within 0 to 6
        // user prompted again if input entered wrong once, just like mode select
        do{
            choice = get_int("Enter your choice: ");
            if (choice<0 || choice>6){
                printf("\nInvalid Choice, Enter 0,1,2,3,or 4\n");
            }
        }
        while (choice<0 || choice>6);
        return choice;

    //returns 0/1/2/3/4/5/6
    }
}

//determines random input for computer
int computer_input(int gesture_count){
    int randomChoice = (rand()%gesture_count);
        //generates random number from 0 to gesture_count-1 using time and rand functions
    return randomChoice;
}

//determines scores for a round, 0=draw, 1=win, -1=lose for player1 with choice1
//c1= player1 choice, c2= player2 choice
//can work for two types of RPS games(5 and 7)
//EXT-1 and EXT 2 implemented here
int round_score(int c1,int c2,int gesture_count){

    if (gesture_count==5){
        int scores[5][5] = {
    //  r  p  s sp l
        {0,-1,1,-1,1}, //r
        {1,0,-1,1,-1}, //p
        {-1,1,0,-1,1}, //s
        {1,-1,1,0,-1}, //sp
        {-1,1,-1,1,0}  //l
        //table format for scores where r,p,s,sp,l is for rock paper scissor spock lizard
        };
        return scores[c1][c2];
    }
    else{
        int scores[7][7]= {
    //   r  w a  p sp s f
        {0,-1,-1,-1,1,1,1}, //r
        {1,0,-1,-1,-1,1,1}, //w
        {1,1,0,-1,-1,-1,1}, //a
        {1,1,1,0,-1,-1,-1}, //p
        {-1,1,1,1,0,-1,-1}, //sp
        {-1,-1,1,1,1,0,-1}, //s
        {-1,-1,-1,1,1,1,0}  //f
        //table format for scores where  r,w,a,p,sp,s,f is for rock water air paper sponge scissor fire
        };
        return scores[c1][c2];
        // outputs either 1,-1,0 (win,lose, or draw for player 1)
    }
}

//determines winner of a round and deals with the inputs according to the mode selected
int round_winner(int mode_no,int gesture_count){

int c1,c2; //choices
    //infinite loop, as long as there is tie it will take input
    while(true){
        //inputs according to modes
        if (mode_no==1){ //human v human
            printf("Player 1:\n");
            c1=player_input(gesture_count);
            printf("Player 2:\n");
            c2=player_input(gesture_count);
        }
        else if(mode_no==2){ // human v cpu
            printf("Player 1:\n");
            c1=player_input(gesture_count);
            c2=computer_input(gesture_count);
        }
        else{ //cpu v cpu
            c1=computer_input(gesture_count);
            c2=computer_input(gesture_count);
        }

        if(c1==c2)
        { //if there is a tie, tie happens when both input gestures same
            printf("It is a tie!\n");
            printf("Play Again!\n\n");
            continue; //goes to next iteration, asking for inputs
        }
        else // if no tie,display the choices of player 1 and player 2
        {
            string gestures[7]; //declaring a array of string to store gesture names
            if(gesture_count==5){
                //filling up only 5 names for RPS-5
                gestures[0] = "Rock";
                gestures[1] = "Paper";
                gestures[2] = "Scissor";
                gestures[3] = "Spock";
                gestures[4] = "Lizard";
            }
            else{
                //filling up all 7 spaces for RPS-7
                gestures[0] = "Rock";
                gestures[1] = "Water";
                gestures[2] = "Air";
                gestures[3] = "Paper";
                gestures[4] = "Sponge";
                gestures[5] = "Scissor";
                gestures[6] = "Fire";
            }
            //prints to show which player chose which gesture, for each different mode
            if (mode_no == 1){ //HVH
                printf("Player 1 chose %s and Player 2 chose %s\n\n", gestures[c1], gestures[c2]);
            }
            else if (mode_no == 2){ //HVC
                printf("Player 1 chose %s and Computer 1 chose %s\n\n", gestures[c1], gestures[c2]);
            }
            else{ //CVC
                printf("Computer 1 chose %s and Computer 2 chose %s\n\n", gestures[c1], gestures[c2]);
            }
            break; //break the loop if no tie and all inputs are displayed
        }
    }

    int score=round_score(c1,c2,gesture_count); //return who won based on gesture number, output 0,1,-1

    if (score==1){ //if player 1 win
        if (mode_no==1){ //if HVH
            printf("Player 1 wins!\n");
        }
        else if(mode_no==2){ //if HVC
            printf("Player 1 wins!\n");
        }
        else if(mode_no==3){ //if CVC
            printf("Computer 1 wins!\n");
        }
        return 1; //saying that the first player won (human/computer)
    }
    else if (score==-1){ //if player 1 lose, player 2 win
        if (mode_no==1){//if HVH
            printf("Player 2 wins!\n");
        }
        else if(mode_no==2){//if HVC
            printf("Computer 1 wins!\n");
        }
        else if(mode_no==3){//if CVC
            printf("Computer 2 wins!\n");
        }
        return 2; //saying that the second player won (human/computer)
    }
}

//prints both scores and the player types
void print_round_summary(int s1,int s2, int mode_no){
    //outputs the scores in a:b format and also the HVH/HVC/CVC
    if (mode_no==1){ //HVH
        printf("Player1:Player2 is %i:%i\n\n",s1,s2);
    }
    else if (mode_no==2){ //HVC
        printf("Player1:Computer1 is %i:%i\n\n",s1,s2);
    }
    else if(mode_no==3){ //CVC
        printf("Computer1:Computer2 is %i:%i\n\n",s1,s2);
    }
}

//calculates and prints out who wins at the end looking at total scores
void print_game_winner(int s1, int s2, int mode_no){
    printf("Congrats!! ");
    if(s1>s2){ //if score 1 more then score 2, player 1 or computer 1 wins
        if (mode_no==1){
            printf("Player1 win the game!\n");
        }
        else if(mode_no==2){
            printf("Player1 wins the game!\n");
        }
        else{
            printf("Computer1 wins the game!\n");
        }
    }
    else{ // if score 2  more than score 1
        if (mode_no==1){
            printf("Player2 wins the game!\n");
        }
        else if(mode_no==2){
            printf("Computer1 wins the game!\n");
        }
        else{
            printf("Computer2 wins the game!\n");
        }
    }
}


int main()
{
    srand(time(NULL)); //randomizer based on computer time

    int score1=0,score2=0; //variable initialization

    printf("-----------------------RPS 5/7-----------------------\n");

    int gesture_count = rps_number();

    int mode_no=mode_select(gesture_count); // gets the mode from user

    printf("------------------3 rounds of RPS-%i------------------\n",gesture_count); //declaring how many rounds and game type (RPS-5 or RPS-7)

    for (int i=1;i<4;i++){ //iterates 3 times for 3 rounds
        printf("-----------------------Round %i-----------------------\n\n",i);

        int whoWon = round_winner(mode_no,gesture_count); // round_winner returns which player,1 or 2, won
        if (whoWon==1){
            score1++; //player1 score
        }
        else if (whoWon==2){
            score2++; //player2 score
        }
        print_round_summary(score1,score2,mode_no); //prints summary of each round
    }
    print_line();
    print_game_winner(score1,score2,mode_no); //prints who won
}

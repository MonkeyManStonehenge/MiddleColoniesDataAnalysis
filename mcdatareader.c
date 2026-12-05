#include <stdio.h>
#include <stdlib.h>
FILE *datafile;

char data[13178]; //Adjust the size as needed for the dataset. This one, 4AS1_100, is 13178 chars long.
int dataIndex;




/*S1 DATA IS ORIENTED IN THIS STRUCTURE:
0.    # if unfinished. we will assume that all games are finished here, but later we could add # support. TBH maybe we should just delete that data though.
1.     Points by tile (seperated with space, six entries, standard tile order).
2.     Final Board (not seperated, 25 chars).
3.     Final Score (2-3 chars (could be 1 theoretically)).
4.     Each move made (24 entries, which means the final move made is not counted. 
            We could remedy this by comparing the final board to the board being created to find the final move.
            Each entry begins with the tile type using standard tile order and then is the location using ID 1-25. 
            Skips are no data. Each entry is seperated with a space. Thus, entries are 0-3 chars long). 
5.     Game seperator (Pipe | to seperate each game from each other. Each pipe also has a space after it).
*/

typedef struct {
    int Score;
    int FinalBoard[25];
    int MoveTile[25];
    int MoveLocation[25];
    int PointsByTile[6];
} Game;

int processPBT(int importedIndex, int* pbtLocation) {
    int tileparse;
    char pointBuilder[2];
    int pointBuilderIndex;
    int index = importedIndex;
    for (tileparse = 0; tileparse < 6; tileparse++) {
        pointBuilder[0] = '\0';
        pointBuilder[1] = '\0';
        pointBuilderIndex = 0;
        while ((data[index] != '-') && (data[index] != ' ')) {
            pointBuilder[pointBuilderIndex] = data[index];
            pointBuilderIndex++;
            index++;
        }
        //A full tile has been read
        index++;
        int pointTotal = atoi(pointBuilder);
        pbtLocation[tileparse] = pointTotal;
        printf("Point total for tile %d is %d. \n", tileparse, pointTotal);

    } 
    return index;
}

int processFinalBoard(int importedIndex, int* board) {
    int i;
    int index = importedIndex;
    for (i = 0; i < 25; i++) {
        board[i] = data[index] - '0'; //convert from char to int by subtracting ASCII values
        index++;
    }
    printf("Board is done processing, it begins with %d and ends with %d\n", board[0], board[24]);
    index++;
    return index;
}

int processFinalScore(int importedIndex, int* scoreLocation) {
    char scoreBuilder[3] = "";
    int scoreChar = 0;
    int index = importedIndex;
    while (data[index] != '-') {
        scoreBuilder[scoreChar] = data[index];
        scoreChar++;
        index++;
    }
    int finalScore = atoi(scoreBuilder);
    *scoreLocation = finalScore;
    index++;
    printf("Final Score is %d\n", finalScore);
    return index;
}

void determineMissingMove(int* finalBoard, int* movesTile, int* movesLocation) { 
    // Determine the missing move by comparing the final board to the board being created 
    int board[25] = {0};
    for (int i = 0; i<24; i++) {
        if (movesLocation[i] > 0) { //avoids skips
            board[movesLocation[i]-1] = movesTile[i]; 
        }
    }
    //Expected board has now been created using the moves, time to compare to the actual final board
    int skipCheck = 1;
    for (int i = 0; i < 25; i++) {
        if (board[i] != finalBoard[i]) {
            skipCheck--;
            movesTile[24] = finalBoard[i];
            movesLocation[24] = i;
            printf("Missing move is location %d with tile %d.\n", movesLocation[24], movesTile[24]);
        }
    }
    if (skipCheck == 1) {
        printf("Missing move was a skip, apparently\n");
        movesTile[24] = 0;
        movesLocation[24] = 0;
    }
    else if (skipCheck != 0) {
        printf("BAD NEWS! 2 Missing moves have been spotted, killing program\n");
        abort();
    }

} 

int processMoves(int importedIndex, int* board, int* movesTile, int* movesLocation) { 
    int index = importedIndex - 1; //We do minus one here, since the while loop increases index initially so it can check for a |. 
    int movenum = 0; 
    while (data[index] != '|') {
        if ((data[index] == ' ' && data[index+1] == ' ') || (data[index] == ' ' && data[index+1] == '|')) { //it was a skip
            movesTile[movenum] = 0;
            movesLocation[movenum] = 0;
        }
        else { //it was a move
            index++;
            movesTile[movenum] = data[index] - '0'; //convert from char to int by subtracting ASCII values
            index++;
            if ((data[index+1] == ' ') || (data[index+1] == '|')) //movesLocation is length 1
            {
                movesLocation[movenum] = data[index] - '0';
            }
            else { //movesLocation is length 2
                movesLocation[movenum] = (10 * (data[index] - '0')) + (data[index+1] - '0');
                index++;
            }
        }

        movenum++;
        index++;

    }
    //All moves except for the missing move are complete
    printf("Processmoves is done, im not going to tell you about it though \n");
    determineMissingMove(board, movesTile, movesLocation);
    index++;
    return index;
} 
 

 
 
void parseDataFile()  {  
    Game games[100]; //Assuming 100 games in the dataset 
    int gameindex = 0; 
    dataIndex = 0; 
    for (gameindex = 0; gameindex < 100; gameindex++) {
        printf("\n\nGAME %d NOW BEING CHECKED\n\n", gameindex);
        dataIndex = processPBT(dataIndex, &games[gameindex].PointsByTile[0]); //pass the address to games[gameindex].PointsByTile[0], where processPBT will write to 0-5 in pointsbytile
        dataIndex = processFinalBoard(dataIndex, &games[gameindex].FinalBoard[0]);
        dataIndex = processFinalScore(dataIndex, &games[gameindex].Score);
        dataIndex = processMoves(dataIndex, &games[gameindex].FinalBoard[0], &games[gameindex].MoveTile[0], &games[gameindex].MoveLocation[0]); //FinalBoard, arg 2, is an input
        //NOTE: after a bar is found, increase dataIndex by one - there's a space after each bar not accounted for in processPBT
        dataIndex++;
    }

    printf("games have been parsed");
    
}




int main() {
    datafile = fopen("MCDataset4AS1_100.txt", "r"); //Change as needed for other files. Perhaps in the future add reading from multiple files too
    if (datafile == NULL) {
        printf("Failed to open file.\n");
        return 1;
    }
    fread(data, 1, sizeof(data), datafile);
    parseDataFile();
    fclose(datafile);
}
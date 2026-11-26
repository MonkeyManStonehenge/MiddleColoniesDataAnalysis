#include <stdio.h>
#include <stdlib.h>
FILE *datafile;

char data[13178]; //Adjust the size as needed for the dataset
int dataIndex;

/*DATA IS ORIENTED IN THIS STRUCTURE:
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

int processFinalBoard(int importedIndex) {
    int i;
    int index = importedIndex;
    for (i = 0; i < 25; i++) {
        // Process each character of the final board
        index++;
    }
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
    printf("Final Score is %d\n", scoreBuilder);
    return index;
}

int processMoves(int importedIndex) {
    int index = importedIndex;
    int i;

}

int determineMissingMove(int importedIndex) {
    // Determine the missing move by comparing the final board to the board being created
}


void parseDataFile()  { 
    Game games[100]; //Assuming 100 games in the dataset
    int gameindex = 0;
    dataIndex = 0;
    for (gameindex = 0; gameindex < 100; gameindex++) {
        printf("\n\nGAME %d NOW BEING CHECKED\n\n", gameindex);
        dataIndex = processPBT(dataIndex, &games[gameindex].PointsByTile[0]);//pass the address to games[gameindex].PointsByTile[0], where processPBT will write to 0-5 in pointsbytile
        //TO ADD dataIndex = processFinalBoard();
        dataIndex = processFinalScore(dataIndex, &games[gameindex].Score);
        //TO ADD dataIndex = processMoves() ||||| This one will require 4 args since there are two lists to return in, and the board is necessary as an input too.

        //NOTE: after a bar is found, increase dataIndex by one - there's a space after each bar not accounter for in processPBT

    }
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
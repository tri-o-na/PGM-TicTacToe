#include <stdio.h>
#include <string.h>
#include <math.h>

int NumOfPossibleMoves = 0;
double ModelCoefficent[9]; // Array that contains the coefficient of the model to use as the weights
double ModelIntercept; // Variable that contains the intercept of the model to use as the bias

// Set up the model to be useable
void InitMLModel();
void InitMLModelEasy();

// Main Function to call for the AI to perform its move. Returns Board Coordinate in 1D array format. InitModel Function should be called once beforehand
int GetMLAIMove(int currentBoard[3][3]);

// AI Logic Flow
int GetNextPossibleMoves(int _possibleMoves[9][10], int currentBoard[3][3]);
void EvalutePossibleMoves(int _possibleMoves[9][10], double _possibleMoveScores[9]);
int SelectNextMove(double _possibleMovesScores[9]);
int GetAIMoveBoardCoord(int _possibleMoves[9][10], int selectedMoveIndex);

// Logistic Regression Functions
double SigmoidFunction(double x);
double Evaluate(int _possibleBoard[10], double _modelCoef[9], double _modelIntercept);

// Math Conversion of 1D board coordinate to 2D coordinates. Updates the value rowPos and colPos
void Convert1DBoardCoordTo2DCoord(int boardCoord1D, int *rowPos, int *colPos);


// Debugging Purposes
void PrintMLBoard(int board[10]);
void PrintMLBoardPossibleMoves(int _possibleMoves[9][10]);
void PrintPossibleScores(double _possibleMovesScores[9]);
void PrintModelInfo();
void TestMLAI();

// Initialize the trained model data. Get the model's coefficient and intercept to use as weights and bias for Logistic Regression
void InitMLModel(){
    FILE *ModelCoefficentFile = fopen("logisticregression_coef.txt","r"); // Open the file that contains the trained Model's Coefficient on read only mode
    for (int i = 0; i < 9; i++){
        fscanf(ModelCoefficentFile,"%lf", &ModelCoefficent[i]); // Store the values found in the txt file into the Model Coefficient Array. One value per line. Max number is 9 due to the 9 grid space
    }
    fclose(ModelCoefficentFile); // Close the file afterwards

    // Open the file that contains the trained Model's Intercept on read only mode and store it to ModelIntercept variable. Close the file afterwards
    FILE *ModelInterceptFile = fopen("logisticregression_intercept.txt","r");
    fscanf(ModelInterceptFile, "%lf", &ModelIntercept);
    fclose(ModelInterceptFile);

    PrintModelInfo();
}

// Initialize the default model data. Get the model's coefficient and intercept to use as weights and bias for Logistic Regression
void InitMLModelEasy(){
    FILE *ModelCoefficentFile = fopen("defaultlogisticregression_coef.txt","r"); // Open the file that contains the default Model's Coefficient on read only mode
    for (int i = 0; i < 9; i++){
        fscanf(ModelCoefficentFile,"%lf", &ModelCoefficent[i]); // Store the values found in the txt file into the Model Coefficient Array. One value per line. Max number is 9 due to the 9 grid space
    }
    fclose(ModelCoefficentFile); // Close the file afterwards

    // Open the file that contains the default Model's Intercept on read only mode and store it to ModelIntercept variable. Close the file afterwards
    FILE *ModelInterceptFile = fopen("defaultlogisticregression_intercept.txt","r");
    fscanf(ModelInterceptFile, "%lf", &ModelIntercept);
    fclose(ModelInterceptFile);

    PrintModelInfo();
}

// Main Function to call in the tictactoe.c function. Takes the current board as an input which will determine the AI next Move
int GetMLAIMove(int currentBoard[3][3]){
    int possibleMoves[9][10] = {}; // Initialize the possible moves for the AI
    double possibleMoveScores[9] = {}; // Initialize the possible move score to use as reference

    NumOfPossibleMoves = GetNextPossibleMoves(possibleMoves,currentBoard); // Update the possible moves with reference to the current board and the remaining empty spaces
    EvalutePossibleMoves(possibleMoves,possibleMoveScores); // Update the possible move scores through the logistic regression model
    
    int selectedMove = SelectNextMove(possibleMoveScores); // Select the move to make based on the possible move scores. (Highest)
    int boardCoord = GetAIMoveBoardCoord(possibleMoves,selectedMove); // Get the boardCoord value of that possible move and return it to the tictactoe.c

    return boardCoord;
}

// Get the list of possible moves available from the current board. Returns the number of possible moves the AI is able to make. 
int GetNextPossibleMoves(int _possibleMoves[9][10], int currentBoard[3][3])
{
    int currentBoard_ML[9]; // Variable to use for board info on ML side. Convert the 2D board array to 1 array
    int ml_Index = 0;

    // Convert the board from 2D array to 1D array to fit the data set structure
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            currentBoard_ML[ml_Index] = currentBoard[row][col];
            ml_Index++;
        }
    }

    int possibleIndex = 0; // Variable to count the amount of possible moves the AI have

    // Check through the current board to see any empty spaces
    for (int i = 0; i < 9; i++)
    {
        // If there is empty space, store it as one of the possible moves to make in the _possibleMoves 2D array
        // _possibleMoves 2D array will take the current possibleIndex and store the board info with the possible move made
        // _possibleMoves[index][9] will store the grid position of the possible move
        if (currentBoard_ML[i] == 0)
        {
            for (int a = 0; a < 9; a++)
            {
                _possibleMoves[possibleIndex][a] = currentBoard_ML[a]; // Store the board info into the possible moves 2D array using the current possibleIndex
            }
            _possibleMoves[possibleIndex][i] = 2; // Update the board to replace the empty space to be the possible move
            _possibleMoves[possibleIndex][9] = i; // Store the coordinate of the possible move
            possibleIndex++; // Update the current possibleIndex value
        }
    }

    return possibleIndex;
}

// Get the evaluation scores of all the possible moves and store into _possibleMoveScore array
void EvalutePossibleMoves(int _possibleMoves[9][10], double _possibleMovesScores[9]){
    // Runs the Evaluate Function for each possible moves avaible. Only loops through based on the number of possible moves avaiable
    for (int i = 0; i < NumOfPossibleMoves; i++){
        _possibleMovesScores[i] = Evaluate(_possibleMoves[i], ModelCoefficent, ModelIntercept); // Stores the evaluation score results to variable array possibleMoveScores
    }
}

// From the possibleMoveScores array, select the one with the highest score to be the one the AI chooses to move
int SelectNextMove(double _possibleMovesScores[9])
{
    double highestScore = _possibleMovesScores[0]; // Initialize the highestScore value to be the first value from the array
    int highestScoreIndex = 0; // Variable to get the position of the highestScore in the array. Defaults to the first position of the array

    // Search through the array. If there is a higher score, set the highestScore to be that value. Update the highestScoreIndex to that array position instead.
    for (int i = 1; i < NumOfPossibleMoves; i++)
    {
        printf("Score Index %d : %lf\n",i,_possibleMovesScores[i]);

        if (_possibleMovesScores[i] > highestScore)
        {
            highestScore = _possibleMovesScores[i];
            highestScoreIndex = i;
        }
    }

    return highestScoreIndex;
}

// Returns the board coordinate of the move. The main.c file will need to convert it the value to rowPos and colPos since that file grid is in 2D array.
int GetAIMoveBoardCoord(int _possibleMoves[9][10], int selectedMoveIndex)
{
    int boardCoord = _possibleMoves[selectedMoveIndex][9]; // Get the value stored in the _possibleMoves[SelectedMoveIndex] array that represent the grid coordinate of the possible move
    printf("Selected Move: %d\n",selectedMoveIndex);
    return boardCoord;
}

// Updates the rowPos and colPos pointer values to their respective grid value based on the boardCoord 
void Convert1DBoardCoordTo2DCoord(int boardCoord1D, int *rowPos, int *colPos){
    switch(boardCoord1D){
        case 0: // Top Left
        *rowPos = 0;
        *colPos = 0;
        break;
    case 1: // Top Mid
        *rowPos = 0;
        *colPos = 1;
        break;
    case 2: // Top Right
        *rowPos = 0;
        *colPos = 2;
        break;
    case 3: // Mid Left
        *rowPos = 1;
        *colPos = 0;
        break;
    case 4: // Mid Mid
        *rowPos = 1;
        *colPos = 1;
        break;
    case 5: // Mid Right
        *rowPos = 1;
        *colPos = 2;
        break;
    case 6: // Bottom Left
        *rowPos = 2;
        *colPos = 0;
        break;
    case 7: // Bottom Mid
        *rowPos = 2;
        *colPos = 1;
        break;
    case 8: // Bottom Right
        *rowPos = 2;
        *colPos = 2;
        break;
    default:
        printf("This should not appear btw. Convert1DBoardCoordTo2DCoord error. %d", boardCoord1D);
        break;
    }
}

// Sigmoid function to convert value within the logistic curve for Logistic Regression within 0 to 1.
double SigmoidFunction(double x){
    double value = 1.0 / (1.0 + exp(-x)); // Sigmoid Formula
    return value;
}

// Evaluate function to get a board evaluation score using logistic regression. Requires the board, the model's coefficient and intercept
double Evaluate(int _possibleBoard[10], double _modelCoef[9], double _modelIntercept){
    // Set the score to the model's intercept to set the bias
    double score = _modelIntercept;

    // Add to score the boardgridValue along with the model's coefficient which the coefficient functions as the weights in the model
    for (int  i = 0; i < 9; i++){
        int boardGridValue = _possibleBoard[i];
        
        if (boardGridValue == 2) boardGridValue = 1; // Convert the value of O to 1 (Convert for the AI perspective)
        else if (boardGridValue == 1) boardGridValue = -1; // Convert the value of X to -1 (Convert for the AI perspective)

        score += (boardGridValue * _modelCoef[i]); // Get the total scores by adding in the boardGridValue times their respective weights (Model's coefficent)
    }

    // Convert the overall score within the logistic curve to get Probability of X wining and return
    return SigmoidFunction(score);
}

// For Debugging Purposes
void PrintMLBoard(int board[10])
{
    printf("      %d,%d,%d\n      %d,%d,%d\n      %d,%d,%d\n",
           board[0], board[1], board[2],
           board[3], board[4], board[5],
           board[6], board[7], board[8]);
}

void PrintMLBoardPossibleMoves(int _possibleMoves[9][10])
{
    for (int i = 0; i < NumOfPossibleMoves; i++)
    {
        PrintMLBoard(_possibleMoves[i]);
        printf("\n");
    }
}

void PrintPossibleScores(double _possibleMovesScores[9]){
    for(int i = 0; i < NumOfPossibleMoves; i++){
        printf("%d Possible Move Score: %f\n", i, _possibleMovesScores[i]);
    }
    printf("\n");
}

void PrintModelInfo(){
    printf("Model Info");
    printf("\nModel Intercept: %.20lf",ModelIntercept);
    for(int i = 0; i < 9; i++){
        printf("\nModel Coefficient %d value: %.20lf",i,ModelCoefficent[i]);
    }
    printf("\n\n");
}

void TestMLAI(){
    InitMLModel();    
    PrintModelInfo();

    int board[3][3] = {{1, 0, 0},
                       {2, 1, 0},
                       {0, 1, 0}};

    int possibleMoves[9][10] = {};

    // NumOfPossibleMoves = GetNextPossibleMoves(possibleMoves, board);

    // PrintMLBoardPossibleMoves(possibleMoves);

    // double possibleMovesScores[9] = {};
    
    // EvalutePossibleMoves(possibleMoves,possibleMovesScores);
    // PrintPossibleScores(possibleMovesScores);

    // int selectedMove = SelectNextMove(possibleMovesScores);

    // printf("SEEEEEEEEEEEEEEEEEEEEEEEELECTING MOVE\n");
    // PrintMLBoard(possibleMoves[selectedMove]);
    // GetAIMoveBoardCoord(possibleMoves,selectedMove);

    int boardCoord = GetMLAIMove(board);
    printf("\nMove to Coord: %d",boardCoord);
}
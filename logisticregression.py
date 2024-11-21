import numpy as np
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import accuracy_score, confusion_matrix
from sklearn.model_selection import train_test_split

EvaulationModel = LogisticRegression(max_iter=10000, solver='lbfgs') #Create the LogisticRegression Model
NumRows = 958 #Set the numbers of rows to search through the data set files. Max is 958
GameData = [[0,0,0,0,0,0,0,0,0]] # Variable to store the Game Data values from data set file
GameOutcome = [] # Variable to store the Game Outcome values from data set file

# Initialize the Evaluation Model with the Updated/Default GameData and GameOutcoe values as training/testing data
def InitEvaluationModel(GameData, GameOutcome):
    # Convert the GameData and Gameoutcome array into numpy arrays
    GameData_np = np.array(GameData)
    GameOutcome_np = np.array(GameOutcome)

    # Split the Data Set into training data and testing data
    GameData_train, GameData_test, GameOutcome_train, GameOutcome_test = train_test_split(GameData_np, GameOutcome_np, test_size=0.2)

    # Insert the training data into the model
    EvaulationModel.fit(GameData_train,GameOutcome_train)

    # Test the overall accuracy
    EvaulationModelOutcome = EvaulationModel.predict(GameData_test)
    accuracy = accuracy_score(GameOutcome_test, EvaulationModelOutcome)
    print(f"\nOverall Accuracy: {accuracy}")

    # Get the Probability of Error, 1 - accuracy
    ProbabilityOfError = 1 - accuracy
    print(f"Probability of Error: {ProbabilityOfError}")

    # Get the Confusion Matrix
    confusionMatrixResult = confusion_matrix(GameOutcome_test, EvaulationModelOutcome)
    print(f"\nConfusion Matrix Result:\n TN: {confusionMatrixResult[0][0]}    FP: {confusionMatrixResult[0][1]}\n FN: {confusionMatrixResult[1][0]}     TP: {confusionMatrixResult[1][1]}")

# Testing the model with new board for its prediction
def TestEvalutateBoard(ListOfPossibleMoves):
    EvaluationScores = []
    print("Model coefficients:", EvaulationModel.coef_)  # Print the learned coefficients

    # For every board to test, convert into numpy array. Then predict the outcome of O winning with the probabilty
    for possibleMove in ListOfPossibleMoves:
        possibleMove_np = np.array([possibleMove])
        print("\nTEST ")
        print(str(possibleMove[0])+" | "+ str(possibleMove[1]) +" | "+ str(possibleMove[2]) + "\n" + str(possibleMove[3]) +" | "+ str(possibleMove[4]) +" | "+ str(possibleMove[5]) + "\n" + str(possibleMove[6]) +" | "+ str(possibleMove[7]) +" | "+ str(possibleMove[8]) + "")

        boardScore = EvaulationModel.predict(possibleMove_np) # Predict whether O wins. 1 = O wins, O = X wins or Draw
        boardProb = EvaulationModel.predict_proba(possibleMove_np)[0][1] # Probabilty of O to win
        
        EvaluationScores.append(boardProb) # Add the current board probabilty to the Evaluation Score list.
        print(f"Move {possibleMove}: Score: {boardScore}, Probability: {boardProb}")
    return EvaluationScores

# Save the current Model to a txt file. Save the coefficient and intercept for the ML.c file to use in its prediction calcuations
# Support custom model save by having a custom string as the input to the function. Currently defaultlogisticregression_x.txt is using default values while logisticregresion_x.txt is using values from the given data sets
def SaveModel(name):
    coefString = name + "logisticregression_coef.txt"
    interceptString = name + "logisticregression_intercept.txt"

    np.savetxt(coefString,EvaulationModel.coef_, delimiter='\n') # Save the array into a text file in a 1 value per new line format
    np.savetxt(interceptString,EvaulationModel.intercept_)
    print("\nModel Saved\n")

# Get the tic tac toe.data file and extra the values in it into GameData and GameOutcome
def LoadDataSetFile(numRows):
    GameData.clear()    # reset the variables
    GameOutcome.clear() # to its default state

    DataSetFile = open("tic-tac-toe.data","r") # open the file on read only mode

    # read the string in the same line per row. Repear for numRows amount of times
    for i in range(numRows):
        substring = DataSetFile.readline()
        substringList = substring.split(",") # Get the substring to convert into array values. Seperate value per "," in the substring. 
        substringList[-1] = substringList[-1].strip() # remove the "\n" from the last value in the array
        ConvertData(substringList, i) # Convert the substring list to the coresponding values and store into GameData and GameOutcome respectively
        print(str(i) + " GameData: " + str(GameData[i]) + " Outcome: " + str(GameOutcome[i]))

    DataSetFile.close() # close the file since no longer needed

# Convert the substring list to the corresponding value for the Model to use
def ConvertData(substringList, index):
    valueArray = []
    for i in range(10): # Go through the substring list which contains 10 items
        value = 0

        # Convert from the data set. Need to swap the x and o values as the dataset is lean towards X perspective while the actual game AI is from the O perspective
        match substringList[i]:
            case 'x':
                value = 1
            case 'o':
                value = -1
            case 'b':
                value = 0
            case 'positive':
                value = 1
            case 'negative':
                value = 0
        
        if (i == 9): # When reached the last item in the substring list, add  the value into GameOutcome instead
            GameOutcome.append(value)
        else : # else, add the rest in the valueArray to add in GameData afterwards
            valueArray.append(value)
    GameData.append(valueArray) # Add the valueArray to GameData

# Use this function to Init and Save the default version of the model. Only trained using 12 sets of data.
def DefaultModel(ListOfPossibleMoves):
    # # Default Data
    GameData = [
    [1, 1, 1, 0, 0, 0, 0, 0, 0],        # O wins top row
    [0, 0, 0, 1, 1, 1, 0, 0, 0],        # O wins middle row
    [0, 0, 0, 0, 0, 0, 1, 1, 1],        # O wins bottom row
    [1, 0, 0, 0, 1, 0, 0, 0, 1],        # O wins left diagonally
    [0, 0, 1, 0, 1, 0, 1, 0, 0],        # O wins right diagonally
    [-1, -1, -1, 0, 0, 0, 0, 0, 0],     # X wins top row
    [0, 0, 0, -1, -1, -1, 0, 0, 0],     # X wins middle row
    [0, 0, 0, 0, 0, 0, -1, -1, -1],     # X wins bottom row
    [-1, 0, 0, 0, -1, 0, 0, 0, -1],     # X wins left diagonally
    [0, 0, -1, 0, -1, 0, -1, 0, 0],     # X wins right diagonally
    [1, 1, -1, -1, -1, 1, 1, -1, -1],   # Draw
    [-1, -1, 1, 1, 1, -1, -1, 1, 1]     # Draw
    ]

    GameOutcome = [1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0]  # O wins = 1, X wins or Draw = 0

    InitEvaluationModel(GameData, GameOutcome)
    SaveModel("default")
    EvaluationScores = TestEvalutateBoard(ListOfPossibleMoves)
    print(f"\nEvaluation Results: {EvaluationScores}\n")

# Use this function to Init and Save the Data set version of the model. Trained with using 958 sets of data.
def DataSetModel(ListOfPossibleMoves):
    LoadDataSetFile(NumRows) # Set GameData and GameOutcome to use the data from the data set file

    InitEvaluationModel(GameData,GameOutcome)
    SaveModel("")
    EvaluationScores = TestEvalutateBoard(ListOfPossibleMoves)
    print(f"\nEvaluation Results: {EvaluationScores}\n")

# Create a set of custom boards to see the model's evaluations / predictions
ListOfPossibleMoves = [
    [-1, -1, -1, 0, 0, 0, 0, 0, 0],
    [1, 1, -1, -1, -1, 1, 1, 1, 1],
    [1, 1, 1, -1, 0, 0, 0, 0, -1],
    [-1, -1, 0, 1, 1, 1, 0, -1, 0],
    [-1, -1, -1, 1, 1, 0, 0, 0, -1],
    [1, 1, 1, 0, 0, 0, 0, 0, 0],
]

UseDefault  = False # A boolean variable to set which model to use. Defaults to false, using the data set models instead

if (UseDefault):
    DefaultModel(ListOfPossibleMoves)
else:
    DataSetModel(ListOfPossibleMoves)
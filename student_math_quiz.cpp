#include <iostream>
#include <cstdlib>

using namespace std;

// Header
void Header(string Message)
{
    cout << "\n-------------------------------\n";
    cout << Message << "\n";
    cout << "-------------------------------\n";
}

// Footer
void Footer()
{
    cout << "\n-------------------------------\n";
}

// Reset Screen
void RestScreen()
{
    printf("\033]111\007");
}

// is Pass
void SetScreenColor(bool Pass)
{
    if (Pass)
        printf("\033]11;#13AA09\007"); // #13AA09
    else 
        printf("\033]11;#CD0C23\007"); // #CD0C23
}

// Read Number In Range
short ReadNumberInRange(short From, short To, string Message)
{
    short Number = 0;

    do
    {
        cout << Message;
        cin >> Number;

        while (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            cout << "Invalid Number! Please enter a valid one: ";
            cin >> Number;
        }

    } while (Number < From || Number > To);

    return Number;
}

// Random Number
int RandomNumber(int From, int To)
{
    int RandomNumber = 0;
    RandomNumber = rand() % (To - From + 1) + From;

    return RandomNumber;
}

// Read Number of Questions
short ReadHowManyQuestions()
{
    short NumberOfQuestions = ReadNumberInRange(1, 10, "\nHow Many Questions do you want to answer 1 to 10 ? ");
    return NumberOfQuestions;
}

// Operation Type
enum enOperationType
{
    Add = 1,
    Sub = 2,
    Mul = 3,
    Div = 4,
    MixOp = 5,
};

// Read Operation Type
enOperationType ReadOpType()
{
    return (enOperationType)ReadNumberInRange(1, 5,
        "\nEnter Operation Type [1] Add, [2] Sub, [3] Mul, [4] Div, [5] Mix ? ");
}

// Question Level
enum enQuestionsLevel
{
    EasyLevel = 1,
    MedLevel = 2,
    HardLevel = 3,
    Mix = 4
};

// Read Questions Level
enQuestionsLevel ReadQuestionsLevel()
{
    return (enQuestionsLevel)ReadNumberInRange(1, 4,
        "\nEnter Questions Level [1] Easy, [2] Med, [3] Hard, [4] Mix ? ");
}

// Question 
struct stQuestion
{
    short QuestionNumber = 0;
    int Number1 = 0;
    int Number2 = 0;
    enQuestionsLevel QuestionsLevel;
    enOperationType OpType;
    int PlayersAnswer = 0;
    int CorrectAnswer = 0;
    bool AnswerResult = false;
};

// Quizz 
struct stQuizz
{
    stQuestion QuestionList[100];
    short NumberOfQuestions = 0;
    enQuestionsLevel QuestionsLevel;
    enOperationType OpType;
    short RightAnswersCounter = 0;
    short WrongAnswersCounter = 0;
    bool isPass = false;
};

// Operation Name
string ReadOpTypeName(enOperationType OperationType)
{
    string OperationNames[5] = {"Add", "Sub", "Mul", "Div", "Mix"};
    return OperationNames[OperationType - 1];
}

// Question Level Name
string ReadQuestionsLevelName(enQuestionsLevel QuestionsLevel)
{
    string QuestionsLevelNames[4] = {"Easy", "Medium", "Hard", "Mixed"};
    return QuestionsLevelNames[QuestionsLevel - 1];
}

// Operation ID
short OpTypeID(enOperationType OperationType)
{
    char OperationTypes[4] = {1, 2, 3, 4};
    if (OperationType == 5)
        return OperationTypes[RandomNumber(0, 3)];
    else
        return OperationTypes[OperationType - 1];
}

// Question Level ID
short QuestionsLevelID(enQuestionsLevel QuestionsLevel)
{
    char QuestionsLevels[3] = {1, 2, 3};
    if (QuestionsLevel == 4)
        return QuestionsLevels[RandomNumber(0, 2)];
    else
        return QuestionsLevels[QuestionsLevel - 1];
}

// Operation Symbol
char GetOperationSymbol(short OpTypeID)
{
    char OperationSymbols[4] = {'+', '-', '*', '/'};
    return OperationSymbols[OpTypeID - 1];
}

// Read Random Number
int ReadRandomNumber(short QuestionLevelID)
{
    int Number = 0;
    switch (QuestionLevelID)
    {
    case enQuestionsLevel::EasyLevel:
        Number = RandomNumber(1, 10);
        break;
    case enQuestionsLevel::MedLevel:
        Number = RandomNumber(11, 50);
        break;
    case enQuestionsLevel::HardLevel:
        Number = RandomNumber(51, 100);
        break;
    }
    return Number;
}

// Right Answer
int SimpleCalculator(int Number1, int Number2, short OperationTypeID)
{
    short Answer = 0;
    switch (OperationTypeID)
    {
    case enOperationType::Add:
        Answer = Number1 + Number2;
        break;
    case enOperationType::Sub:
        Answer = Number1 - Number2;
        break;
    case enOperationType::Mul:
        Answer = Number1 * Number2;
        break;
    case enOperationType::Div:
        Answer = Number1 / Number2;
        break;
    }
    return Answer;
}

// Player's Answer
int ReadQuestionAnswer()
{
    short Answer;
    cin >> Answer;
    return Answer;
}

// Generate Question
stQuestion GenerateQuestion(enQuestionsLevel QuestionsLevel, enOperationType OpType)
{
    stQuestion Question;

    Question.OpType = OpType;
    Question.QuestionsLevel = QuestionsLevel;

    Question.Number1 = ReadRandomNumber(QuestionsLevelID(QuestionsLevel));
    Question.Number2 = ReadRandomNumber(QuestionsLevelID(QuestionsLevel));

    Question.CorrectAnswer = SimpleCalculator(Question.Number1, Question.Number2, OpTypeID(Question.OpType));

    return Question; 
}

// Generate Quizz Questions
void GenerateQuizzQuestions(stQuizz& Quizz)
{
    for (short Question = 0; Question < Quizz.NumberOfQuestions; Question++)
    {
        Quizz.QuestionList[Question] = GenerateQuestion(Quizz.QuestionsLevel, Quizz.OpType);
    }
}

// Print The Question
void PrintTheQuestion(stQuizz& Quizz, short QuestionNumber)
{
    cout << "\n";
    cout << "Question [" << QuestionNumber + 1 << "/" << Quizz.NumberOfQuestions << "]\n\n";
    cout << Quizz.QuestionList[QuestionNumber].Number1 << "\n";
    cout << Quizz.QuestionList[QuestionNumber].Number2 << " ";
    cout << GetOperationSymbol(OpTypeID(Quizz.OpType)) << "\n";
    cout << "---------\n";

}

// Correct The Question Answer
void CorrectTheQuestionAnswer(stQuizz& Quizz, short QuestionNumber)
{
    if (Quizz.QuestionList[QuestionNumber].PlayersAnswer == Quizz.QuestionList[QuestionNumber].CorrectAnswer)
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = true;
        Quizz.RightAnswersCounter++;

        cout << "Your answer is correct :-)\n";
    }
    else
    {
        Quizz.QuestionList[QuestionNumber].AnswerResult = false;
        Quizz.WrongAnswersCounter++;

        cout << "Wrong answer :-(\n";
        cout << "The right answer is: ";
        cout << Quizz.QuestionList[QuestionNumber].CorrectAnswer;
        cout << "\n";
    }
    cout << endl;

    SetScreenColor(Quizz.QuestionList[QuestionNumber].AnswerResult);

}

// Ask and Correct Question List Answers
void AskAndCorrectQuestionListAnswers(stQuizz& Quizz)
{
    for (short QuestionNumber = 0; QuestionNumber < Quizz.NumberOfQuestions; QuestionNumber++)
    {
        PrintTheQuestion(Quizz, QuestionNumber);

        Quizz.QuestionList[QuestionNumber].PlayersAnswer = ReadQuestionAnswer();

        CorrectTheQuestionAnswer(Quizz, QuestionNumber);

    }

    Quizz.isPass = (Quizz.RightAnswersCounter >= Quizz.WrongAnswersCounter);

}

// Final Results Text
string PrintFinalResultsText(bool Pass)
{
    if (Pass)
        return "PASS :-)";
    else
        return "Fail :-(";
}

// Print Quizz Results
void PrintQuizzResults(stQuizz Quizz)
{
    Header(" Final Result is " + PrintFinalResultsText(Quizz.isPass));

    cout << " Number of Questions: " << Quizz.NumberOfQuestions << "\n";
    cout << " Questions Level    : " << ReadQuestionsLevelName(Quizz.QuestionsLevel) << "\n";
    cout << " OpType             : " << ReadOpTypeName(Quizz.OpType) << "\n";
    cout << " Number of Right Answers: " << Quizz.RightAnswersCounter << "\n";
    cout << " Number of Wrong Answers: " << Quizz.WrongAnswersCounter;

    SetScreenColor(Quizz.isPass);

    Footer();
}

// Play Game
void PlayMathGame()
{
    stQuizz Quizz;

    Quizz.NumberOfQuestions = ReadHowManyQuestions();
    Quizz.QuestionsLevel = ReadQuestionsLevel();
    Quizz.OpType = ReadOpType();

    GenerateQuizzQuestions(Quizz);

    AskAndCorrectQuestionListAnswers(Quizz);
    PrintQuizzResults(Quizz);

}

// Start Game
void StartGame()
{
    char PlayAgain = 'Y';

    do
    {
        RestScreen();
        PlayMathGame();

        cout << "\nDo you want to play again? (Y/N) ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');

    cout << "\n";
}

int main()
{
    srand((unsigned)time(NULL));

    StartGame();
    return 0;
}
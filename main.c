
/*
 * Program Name: COP 2220 Project 4
 *
 * Description: words in a file and their frequencies
 *
 * Author: Philimon Tegegn (N01513784)
 *
 * Date: 04/24/2025
 */
#include <stdio.h>
#include <stdlib.h> //Needed for memory functions
#include <string.h>

int Get_Word_Count(char *);
void OutPutFileRows(char *fileName, char **dataVal, int numWords);

int main(void)
{
    // Local declarations
    char **data;
    int nbrWrds = 0;
    char fName[80];

    // Local Statements

    // Read in input file Name
    fscanf(stdin, "%s", fName);
    nbrWrds = Get_Word_Count(fName);

    data = (char **)malloc(nbrWrds * sizeof(char *)); // allocating memory of both columns and rows for char** data

    OutPutFileRows(fName, data, nbrWrds); /*calling the function that dynamically allocated memory for each rows
                                            for char** data and output them in the screen with their occurance
                                            */

    free(data); // freeing memory for all words stored in the rows and columns of the char** data

    return 0;
} // end main

/*
 * Function Name: Get_Word_Count
 *
 * Input Parameters: Function takes a string as the file name.
 *
 * Description: This function will open a filename provided
 *              and read in the number of individual words.
 *
 * Return Value: integer count of words or 0 if failure
 */

int Get_Word_Count(char *fNm)
{
    char *buffer = (char *)malloc(sizeof(char) * 100);
    FILE *fp = fopen(fNm, "r");
    int wrdCnt = 0;
    if (fp != NULL)
    {
        while (fscanf(fp, "%s", buffer) != EOF)
        {
            wrdCnt++;
        }
        fclose(fp);
    } // end if
    return wrdCnt;
} // end function

/*
 * Function Name: OutPutFileRows
 *
 *Input Parameters: string paramater, string array paramater, and integer parameter
 *
 * Description: This function will take filename as first paramater, it opens the file and will dynamically
 *              allocate memory for the second paramater, store the file texts into the dynamically allocated
 *              memory then output the words on the screen, at the same time it will make the words in rows and
 *              output the number of times they occur inside the file as well. The third paramater is the number
 *              of words inside the file
 * Return Value: No return value
 */
void OutPutFileRows(char *fileName, char **dataVal, int numWords)
{
    char *strHold = (char *)calloc(1000, sizeof(char));
    FILE *fileIn;
    char *token;
    int i = 0;
    int countLoop = 0;
    int similarCount = 0;

    fileIn = fopen(fileName, "r");
    if (fileIn == NULL)
    {
        printf("Could not open the file!\n");
        return;
    }

    while (fgets(strHold, 999, fileIn) != NULL)
    {
        token = strtok(strHold, " \n");
        while (token != NULL)
        {
            dataVal[i] = (char *)calloc(30, sizeof(char)); // allocating memory for columns of char** data
            strcpy(dataVal[i++], token);
            token = strtok(NULL, " \n");
        }
    }
    fclose(fileIn);

    free(strHold); // freeing allocated memory for the temporary string holding buffer

    countLoop = i;

    for (int j = 0; j < countLoop; j++)
    {
        similarCount = 0;

        for (int k = 0; k < countLoop; k++)
        {
            if (strcmp(dataVal[j], dataVal[k]) == 0)
                similarCount++;
        } // loop to check similar words

        printf("%s - %d\n", dataVal[j], similarCount);
    }

    for (int j = 0; j < countLoop; j++)
    {
        free(dataVal[j]); // freeing allocated memory for each row of strings inside data
    }

    return;

} // end OutPutFileRows function

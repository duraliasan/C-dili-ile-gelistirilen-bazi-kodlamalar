#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

int patientData[100][5]={{301,3,1,1,2},{404,0,1,0,0},{208,2,1,0,2},{107,1,2,0,3}};

void findPatientIndex(int patientID,int indexNumber)
{
    char charly[5][34]={{"PatientID"},{"Saglik Guvencesi"},{"Muayene Durumu"},{"Engel Durumu"},{"Kardes Sayisi"}};
    for(int k=0;k<5;k++)
    {
        printf("%s:%d\n",charly[k],patientData[indexNumber][k]);
    }
}

float price(int indexNumber)
{
    float ucret,indirim;
    if(patientData[indexNumber][2] == 1)
        ucret = 150;
    else
        ucret = 50;

    switch(patientData[indexNumber][1])
    {
        case 0:
            indirim=0-ucret;
            break;
        case 1:
            indirim=ucret*20/100;
            break;
        case 2:
            indirim=0;
            break;
        case 3:
            indirim=ucret/10;
            break;
        case 4:
            indirim=0;
            break;
        default:
            break;
    }
    switch(patientData[indexNumber][3])
    {
        case 0:
            indirim=indirim+0;
            break;
        case 1:
            indirim=indirim+ucret/10;
            break;
        case 2:
            indirim=indirim+(ucret*30/100);
            break;
        case 3:
            ucret=0;
            break;
        default:
            break;
    }
    ucret=ucret-indirim;
    if(ucret >=10 && patientData[indexNumber][4] >= 3)
        ucret=ucret-10;

    return ucret;
}


int main()
{
    int patientData[100][5]={{301,3,1,1,2},{404,0,1,0,0},{208,2,1,0,2},{107,1,2,0,3}};
    int patientID,a=1,i;
    printf("Please enter patientID\n");
    while(a==1)
    {
        scanf("%d",&patientID);
        for(i=0;i<100;i++)
        {
            if(patientData[i][0]==0)
                break;
            else if(patientID==patientData[i][0])
            {
                a=0;
                break;
            }

        }
        if(a==1)
            printf("You entered wrong ID please enter again\n");

    }
    system("cls");
    findPatientIndex(patientID,i);
    printf("\nUcret:%.2f",price(i));
    getch();

    return 0;
}

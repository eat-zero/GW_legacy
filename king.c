#include <stdio.h>
void system();
struct KING
{
    char name[30];
    int hp,san,energy;
}king;
struct KINGDOM
{
    char name[30];
    long long gold,food,population,farmer,soldier;
}kingdom;
int year=1,go_fuck,n,train;
char x;
void init()
{
    king.hp=100;
    king.san=100;
    king.energy=10;
    kingdom.gold=10000;
    kingdom.food=100;
    kingdom.population=100;
    kingdom.farmer=100;
    kingdom.soldier=0;
}
void p()
{
    system("clear");
    year++;
    train=0;
    printf("YEAR: %d\n\n",year);
    king.energy=10;
    if(year>=50&&year<100)
    {
        king.hp-=5;
    }
    if(year>=100)
    {
        king.hp-=10;
    }
    kingdom.gold+=kingdom.farmer;
    kingdom.food+=2*kingdom.farmer;
    kingdom.food-=2*kingdom.soldier;
    kingdom.food-=kingdom.farmer;
    if(kingdom.food>=0)
    {
        kingdom.farmer+=kingdom.population*0.1;
        kingdom.population*=1.1;
    }
    else
    {
        kingdom.food=-kingdom.food;
        if(kingdom.food<=kingdom.farmer)
        {
            printf("%lld farmers die of hunger!\n",kingdom.food);
            kingdom.farmer-=kingdom.food;
            kingdom.food=0;
        }
        else
        {
            printf("%lld farmers and ",kingdom.farmer);
            kingdom.farmer=0;
            printf("%lld soldiers die of hunger!\n",kingdom.food/2);
            kingdom.soldier-=kingdom.food/2;
            kingdom.food=0;
        }
    }
    kingdom.population=kingdom.farmer+kingdom.soldier;
}
void ph()
{
    printf("h:help\n");
    printf("i:info\n");
    printf("e:end this year\n");
    printf("q:quit\n");
    printf("t:train soldiers\n");
    printf("w:start a war\n");
    printf("m:see a doctor\n");
}
void pi()
{
    printf("KINGDOM:\n");
    printf("NAME:%s\n",kingdom.name);
    printf("GOLD:%lld$\n",kingdom.gold);
    printf("FOOD:%lld\n",kingdom.food);
    printf("POPULATION:%lld\n",kingdom.population);
    printf("FARMER:%lld\n",kingdom.farmer);
    printf("SOLDIER:%lld\n",kingdom.soldier);
    printf("\n");
    printf("KING:\n");
    printf("NAME:%s\n",king.name);
    printf("HP:%d\n",king.hp);
    printf("SAN:%d\n",king.san);
    printf("ENERGY:%d\n",king.energy);
}
int main()
{
    init();
    system("clear");
    printf("KING NAME:");
    scanf("%s",king.name);
    printf("KINGDOM NAME:");
    scanf("%s",kingdom.name);
    system("clear");
    while(getchar()!='\n');
    printf("YEAR: %d\n\n",year);
    while(1)
    {
        if(kingdom.population==0)
        {
            printf("Your people are all dead!\n");
            break;
        }
        if(king.energy<=0)
        {
            king.energy=0;
            printf("You are tired!\n");
        }
        if(king.hp<=0)
        {
            king.hp=0;
            printf("You died!\n");
            break;
        }
        if(king.san<=0)
        {
            king.san=0;
            printf("You are mad!\n");
            break;
        }
        scanf("%c",&x);
        while(getchar()!='\n');
        if(x=='h')
        {
            ph();
        }
        else if(x=='i')
        {
            pi();
        }
        else if(x=='e')
        {
            p();
        }
        else if(x=='q')
        {
            return 0;
        }
        else if(x=='f')
        {
            if(king.energy>=1)
            {
                king.energy--;
                king.hp-=5;
                king.san+=10;
                printf("You fuck yourself!\n");
                if(king.hp<=0)
                {
                    go_fuck=1;
                }
            }
        }
        else if(x=='t')
        {
            if(train)
            {
                printf("You can only train your soldiers once a year!\n");
            }
            else if(king.energy>=1)
            {
                printf("How many soldiers do you want?\n");
                scanf("%d",&n);
                getchar();
                if(n>=0)
                {
                    if(n<=kingdom.farmer)
                    {
                        if(kingdom.gold>=10*n)
                        {
                            king.energy--;
                            kingdom.farmer-=n;
                            kingdom.soldier+=n;
                            kingdom.gold-=10*n;
                            printf("%d soldiers are ready now.\n",n);
                            train=1;
                        }
                        else
                        {
                            printf("You do not have enough gold!\n'");
                        }
                    }
                    else
                    {
                        printf("There are not so many farmers!\n");
                    }
                }
                else if(n<0)
                {
                    if(-n<=kingdom.soldier)
                    {
                        king.energy--;
                        kingdom.farmer-=n;
                        kingdom.soldier+=n;
                        printf("%d farmers are ready now.\n",-n);
                        train=1;
                    }
                    else
                    {
                        printf("There are not so many soldiers!\n");
                    }
                }
            }
        }
        else if(x=='w')
        {
            printf("Which kingdom to start a war with?\n");
        }
        else if(x=='m')
        {
            if(kingdom.gold>=(100-king.hp)*100)
            {
                kingdom.gold-=(100-king.hp)*100;
                king.hp=100;
                printf("You are healthy now!\n");
            }
            else
            {
                printf("You do not have enough gold!\n");
            }
        }
    }
    while(getchar()!='\n');
    if(year>=50)
    {
        printf("ACHIEVEMENT:YOU ARE SO LONG!\n");
        while(getchar()!='\n');
    }
    if(go_fuck)
    {
        printf("ACHIEVEMENT:GO FUCK YOURSELF.\n");
        while(getchar()!='\n');
    }
    printf("G A M E O V E R !\n");
    return 0;
}

void Add(int a,int b, int &result) ;    //Add two numbers and return the result through a reference parameter
void Factorial(int a, int &result) ;    //Find factorial of a number and return that through a reference parameter
void Swap(int &a, int &b) ;            //Swap two numbers through reference arguments


void Add(int a,int b, int &result)
{
    result = a + b;
}


void Factorial(int a, int &result) 
{
    result = 1;
    while(a)
    {
        result = a * (a - 1);
        a--;
    }
}

void Swap(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}
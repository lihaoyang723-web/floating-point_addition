#include <iostream>
#include <cstring>
using namespace std;
int count_num(char *a)
{
    int count = 0;
    for(int i = 0;i<strlen(a);i++)
    {
        if(a[i]!='.') count++;
        else break;
    }
    return count;
}
void f(char *a,int *a1,int *a2,int count)
{
    for(int i = 0;i<count;i++)
    {
        a1[i] = a[i] - '0';
    } 
    for(int i = 0;i<strlen(a) - count - 1;i++)
    {
        a2[i] = a[i + count + 1]  - '0';
    }
}
void sum_half1(int *a,int *b,int *result,int count1,int count2,int &flag,int &len)
{
    int j = count1 - 1;
    for(int i = count2-1;i>=0;i--)
    {
        if(a[j] + b[i] + result[count1 - 1 - j]>=10)
        {
            result[count1 -1 - j] += a[j] + b[i] - 10;
            result[count1 - j] ++;
        }
        else 
        {
            result[count1 - 1 - j] += a[j] + b[i];
        }
        len++;
        j--;
    }
    for(int i = j;i>=0;i--)
    {
        if(result[count1 - 1 - i] + a[i] >= 10 and i != 0)
        {
            result[count1 - 1 - i] = result[count1 - 1 - i] + a[i] - 10;
            result[count1 - i] ++; 
            len++;
        }
        else if(result[count1 - 1 - i] + a[i] >= 10 and i == 0)
        {
            result[count1 - 1 - i] = result[count1 - 1 - i] + a[i] - 10;
            result[count1 - i] ++; 
            len += 2;
        }
        else
        {
            result[count1 - 1 - i] += a[i];
            len++;
        }
    }
}
void sum_half2(int *a,int *b,int *result,int count1,int count2,int &flag,int &len)
{
    for(int i = count1-1;i>=count2;i--)
    {
        result[count1 - 1 - i] += a[i];
        len++;
    }
    for(int i = count2-1;i>=0;i--)
    {
        if(a[i] + b[i] + result[count1 - 1 - i] >=10 and i != 0)
        {
            result[count1 - 1 - i] += a[i] + b[i] - 10;
            result[count1 - i] ++;
        }
        else if(a[i] + b[i] + result[count1 - 1 - i] >= 10 and i == 0)
        {
            result[count1 - 1 - i] += a[i] + b[i] - 10;
            flag++;
            //len++;
        }
        else 
        {
            result[count1 - 1 - i] += a[i] + b[i];
        }
        len++;
    }
}
void add_float(char* a, char* b, char* res) {
    int count1;
    count1 = count_num(a);
    int a1[count1],a2[strlen(a)-count1-1];
    f(a,a1,a2,count1);
    int count2;
    count2 = count_num(b);
    int b1[count2],b2[strlen(b)-count2-1];
    f(b,b1,b2,count2);
    int result1[128] = {},result2[128] = {};
    int flag1 = 0,flag2 = 0,len1 = 0,len2 = 0;
    if(strlen(a)-count1>=strlen(b)-count2)
    {
        sum_half2(a2,b2,result2,strlen(a)-count1-1,strlen(b)-count2-1,flag2,len2);
    }
    else
    {
        sum_half2(b2,a2,result2,strlen(b)-count2-1,strlen(a)-count1-1,flag2,len2);
    }
    if(count1>=count2)
    {
        sum_half1(a1,b1,result1,count1,count2,flag1,len1);
    }
    else
    {
        sum_half1(b1,a1,result1,count2,count1,flag1,len1);
    }
    int i = 0;
    if(flag2==1)
    {
        result1[0]++;
        while(result1[i]>=10)
        {
            i++;
            if(i!=len1)
            {
                result1[i-1] -= 10;
                result1[i] ++;
            }
            else
            {
                len1++;
                result1[i-1] -= 10;
                result1[i]++;
            }
        }
    }
    int z = 0;
    for(int j = len1-1;j>=0;j--)
    {
        res[z] = static_cast<char>(result1[j] + '0');
        z++;
    }
    res[z] = '.';
    z++;
    for(int j = len2-1;j>=0;j--)
    {
        res[z] = static_cast<char>(result2[j] + '0');
        z++;
    }
    res[z] = '\0';
    while(res[0]=='0')
    {
        memmove(res,res+1,strlen(res));
    }
    int x = strlen(res)-1;
    while(res[x]=='0')
    {
        res[x] = '\0';
        x--;
    }
}
int main()
{
    char num1[128], num2[128], res[128];
    cin >> num1;
    cin >> num2;
    add_float(num1, num2, res);
    cout << res << endl;
    return 0;
}
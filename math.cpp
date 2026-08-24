#include <bits/stdc++.h>
using namespace std;
struct node
{
    int t;
    double v;
}ans[105];
string s;
double sum,x1,x2;
bool flag;
int x,cn;
stack<char> a;
stack<double> b;
int cmp(char ch)
{
    if(ch=='+'||ch=='-')
    {
        return 1;
    }
    if(ch=='*'||ch=='/')
    {
        return 2;
    }
    if(ch=='^')
    {
        return 3;
    }
    return -1;
}
int main()
{
    while(true)
    {
        for(int i=1;i<=cn;i++)
        {
            ans[i].t=0;
            ans[i].v=0;
        }
        cn=0;
        while(!a.empty())
        {
            a.pop();
        }
        while(!b.empty())
        {
            b.pop();
        }
        getline(cin,s);
        if(s=="exit")
        {
            exit(0);
        }
        if(s=="")
        {
            continue;
        }
        for(int i=0;i<s.length();i++)
        {
            if(s[i]=='+'||s[i]=='-')
            {
                if(i==0||s[i-1]=='(')
                {
                    s.insert(i,"0");
                }
            }
            if(i!=0&&s[i]=='('&&s[i-1]>='0'&&s[i-1]<='9')
            {
                s.insert(i,"*");
            }
        }
        for(int i=0;i<s.length();i++)
        {
            if((s[i]>='0'&&s[i]<='9')||s[i]=='.')
            {
                sum=0;
                flag=false;
                x=0;
                while((s[i]>='0'&&s[i]<='9')||s[i]=='.')
                {
                    if(flag)
                    {
                        x++;
                    }
                    if(s[i]>='0'&&s[i]<='9')
                    {
                        sum=sum*10+s[i]-'0';
                    }
                    if(s[i]=='.')
                    {
                        flag=true;
                    }
                    i++;
                }
                cn++;
                ans[cn].t=1;
                ans[cn].v=sum/pow(10,x);
            }
            if(s[i]=='+'||s[i]=='-'||s[i]=='*'||s[i]=='/'||s[i]=='^'||s[i]=='('||s[i]==')')
            {
                if(a.empty())
                {
                    a.push(s[i]);
                }
                else if(s[i]=='(')
                {
                    a.push(s[i]);
                }
                else if(s[i]==')')
                {
                    while(a.top()!='(')
                    {
                        cn++;
                        ans[cn].t=2;
                        ans[cn].v=a.top();
                        a.pop();
                    }
                    a.pop();
                }
                else if(cmp(s[i])>cmp(a.top()))
                {
                    a.push(s[i]);
                }
                else
                {
                    while(!a.empty()&&cmp(a.top())>=cmp(s[i]))
                    {
                        cn++;
                        ans[cn].t=2;
                        ans[cn].v=a.top();
                        a.pop();
                    }
                    a.push(s[i]);
                }
            }
        }
        while(!a.empty())
        {
            cn++;
            ans[cn].t=2;
            ans[cn].v=a.top();
            a.pop();
        }
        for(int i=1;i<=cn;i++)
        {
            if(ans[i].t==1)
            {
                b.push(ans[i].v);
            }
            else
            {
                x1=b.top();
                b.pop();
                x2=b.top();
                b.pop();
                if(ans[i].v=='+')
                {
                    b.push(x2+x1);
                }
                if(ans[i].v=='-')
                {
                    b.push(x2-x1);
                }
                if(ans[i].v=='*')
                {
                    b.push(x2*x1);
                }
                if(ans[i].v=='/')
                {
                    b.push(x2/x1);
                }
                if(ans[i].v=='^')
                {
                    b.push(pow(x2,x1));
                }
            }
        }
        cout<<"="<<b.top()<<endl<<endl;
        b.pop();
    }
    return 0;
}

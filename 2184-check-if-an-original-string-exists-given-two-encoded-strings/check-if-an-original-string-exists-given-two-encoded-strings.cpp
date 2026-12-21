class Solution {
public:
    int dp[41][41][2][1000];//0 means pending wildcards belong to s1 otherwise s2
    /*
    suppose we have s=a12b
    and we are currently at index=1
    we encounter "12" which can be interpreted in 2 ways
    1-(???)=3 wildcards
    2-(???....12 times)=12 wildcards
    Therefore somehow we would need to store there possibilities
    having them as strings would make it complicated given that s1 and s2 can be of length 40
    so we maintain a vector that will store the possible wildcard counts given the starting position of a digit sequence


    Suppose we're processing "123".
    At this point, we have three choices:
    -Choice 1:Take only 1
    1 | 2 | 3
    We add 1 to count and recursively process the remaining "23".
    -Choice 2: Take 12
    12 | 3
    We add 12 to count and recursively process "3".
    -Choice 3: Take 123
    123
    We add 123 to count. Nothing remains.


    We would need a variable num that constructs the number we're currently choosing.
    Let num=0 at start
    Now, we iterate from i to end-1:
    for(int k=i;k<end;k++) num=num*10+(s[k]-'0');


    For "123":
    k=1, num=1
    k=2,num=12
    k=3,num=123
    */
    void generate(string &s,int i,int end,int count,vector<int>& v)
    {
        //'end' is the ending index of the digit sequence
        if(i==end)
        {
            v.push_back(count);
            return;
        }
        int num=0;
        for(int k=i;k<=end-1;k++)
        {
            num=num*10+(s[k]-'0');
            generate(s,k+1,end,count+num,v);
        }
    }
    bool func(string &s1,string &s2,int i,int j,int w1,int w2)
    {
        //w1,w2=number of pending wildcards from s1 and s2
        //case 1:Match pending wildcards against each other.
        //case 2:If w1>0,match against the next character of s2.
        //case 3:If w2>0,match against the next character of s1.
        //case 4:If neither has pending wildcards then:
        //-Compare letters.
        //-Expand digit sequences and explore possibilities.

        //matching common wildcards against each other
        int common=min(w1,w2);
        w1-=common;
        w2-=common;

        int flag=0,rem=0;
        if(w1>0) rem=w1;
        else if(w2>0)
        {
            flag=1;
            rem=w2;
        }
        if(dp[i][j][flag][rem]!=-1) return dp[i][j][flag][rem];
        if(i==s1.size() && j==s2.size()) return w1==0 && w2==0;


        //case 1: s1 has pending wildcards
        if(w1>0)
        {
            if(j==s2.size()) return dp[i][j][flag][rem]=false;
            if(isdigit(s2[j]))
            {
                //we are in a digit sequence
                int end=j;
                while(end<s2.size() && isdigit(s2[end])) end++;
                vector<int> v;
                generate(s2,j,end,0,v);
                //we now have some possible wildcard counts for s2
                for(auto e:v)
                {
                    if(func(s1,s2,i,end,w1,e)==true) return dp[i][j][flag][rem]=true;
                }
            }
            else
            {
                //next character is a alphabet
                return dp[i][j][flag][rem]=func(s1,s2,i,j+1,w1-1,0);
            }
            return dp[i][j][flag][rem]=false;
        }
        //case 2: s2 has pending wildcards
        if(w2>0)
        {
            if(i==s1.size()) return dp[i][j][flag][rem]=false;
            if(isdigit(s1[i]))
            {
                int end=i;
                while(end<s1.size() && isdigit(s1[end])) end++;
                vector<int> v;
                generate(s1,i,end,0,v);
                for(auto e:v)
                {
                    if(func(s1,s2,end,j,e,w2)==true) return dp[i][j][flag][rem]=true;
                }
            }
            else
            {
                return dp[i][j][flag][rem]=func(s1,s2,i+1,j,0,w2-1);
            }
            return dp[i][j][flag][rem]=false;
        }
        //case 3: both wildcard counts are zero
        if(i==s1.size() || j==s2.size()) return dp[i][j][flag][rem]=false;
        //next character of s1 is a digit
        if(isdigit(s1[i]))
        {
            int end=i;
            while(end<s1.size() && isdigit(s1[end])) end++;
            vector<int> v;
            generate(s1,i,end,0,v);
            for(auto e:v)
            {
                if(func(s1,s2,end,j,e,w2)==true) return dp[i][j][flag][rem]=true;
            }
            return dp[i][j][flag][rem]=false;
        }
        //next character of s2 is a digit
        if(isdigit(s2[j]))
        {
            //we are in a digit sequence
            int end=j;
            while(end<s2.size() && isdigit(s2[end])) end++;
            vector<int> v;
            generate(s2,j,end,0,v);
            //we now have some possible wildcard counts for s2
            for(auto e:v)
            {
                if(func(s1,s2,i,end,w1,e)==true) return dp[i][j][flag][rem]=true;
            }
            return dp[i][j][flag][rem]=false;
        }
        //both are letters
        if(s1[i]==s2[j]) return dp[i][j][flag][rem]=func(s1,s2,i+1,j+1,0,0);
        return dp[i][j][flag][rem]=false;
    }
    bool possiblyEquals(string s1, string s2) {
        //whenever we encounter a string of digits in either strings we try to expand them into the possibilities
        //say for a12b we can have a?(??)b or a(?)??b or a(????...12 times)b
        //first 2 are same expressions in the sense of wildcard matching
        //now if further down the line we get some other digit string we make it for both these strings(recursion can be helpful here)
        //a digit substring wont exceed a length of 3
        memset(dp,-1,sizeof(dp));
        return func(s1,s2,0,0,0,0);

    }
};
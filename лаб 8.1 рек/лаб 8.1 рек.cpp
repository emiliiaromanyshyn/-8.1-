//Дано літерний рядок, який містить послідовність символів s0, …, sn, … .
//1. Вияснити, чи є серед цих символів пара сусідніх букв “no” або “on”.
//2. Замінити кожну пару сусідніх букв “no” трійкою зірочок “ * **”.

#define _CRT_SECURE_NO_WARNINGS 
#include <iostream> 
#include <cstring>

using namespace std;
int CountPairs(const char* str, int i)
{
	if (str[i + 1] == 0)
		return 0;
    if((str[i] == 'n' && str[i + 1] == 'o') ||
        (str[i] == 'o' && str[i + 1] == 'n'))
        return 1 + CountPairs(str, i + 1);
    else
        return CountPairs(str, i + 1);
}
char* Replace(char* dest, const char* str, char* t, int i)
{
    if (str[i + 1] != 0) 
    {
        if (str[i] == 'n' && str[i + 1] == 'o')
        {
            strcat(t, "***");          
            return Replace(dest, str, t + 3, i + 2); 
        }
        else
        {
            *t++ = str[i++];  
            *t = '\0';
            return Replace(dest, str, t, i);
        }
    }
    else 
    {
        *t++ = str[i++]; 
        *t = '\0';
        return dest;
    }
}

int main()
{
    char str[101];
    cout << "Enter string: ";
    cin.getline(str, 100);

    
    cout << "The string contains " << CountPairs(str, 0)
        << " pairs of 'no' or 'on'." << endl;

    char* dest = new char[151];
    dest[0] = '\0';
    char* result = Replace(dest, str, dest, 0);

    cout << "Modified string: " << result << endl;

    delete[] dest;
    return 0;
}

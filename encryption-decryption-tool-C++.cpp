#include <iostream>
#include<bits/stdc++.h> 
#include <algorithm>

#define SIZE 30

using namespace std;

string encryptMessage(string msg, int a, int b)
{
    string cipher = "";
    for (int i = 0; i < msg.length(); i++)
    {
        if (msg[i] != ' ')
            cipher = cipher + (char)((((a * (msg[i] - 'A')) + b) % 26) + 'A');
        else
            cipher += msg[i];
    }
    return cipher;
}

string decryptCipher(string cipher, int a, int b)
{
    string msg = "";
    int a_inv = 0;
    int flag = 0;

    for (int i = 0; i < 26; i++)
    {
        flag = (a * i) % 26;
        if (flag == 1)
        {
            a_inv = i;
        }
    }
    for (int i = 0; i < cipher.length(); i++)
    {
        if (cipher[i] != ' ')
        {
            int x = (a_inv * (cipher[i] - 'A' - b + 26)) % 26;
            msg += (char)(x + 'A');
        }
        else
        {
            msg += cipher[i];
        }
    }

    return msg;
}

void toLowerCase(char plain[], int ps)
{
    int i;
    for (i = 0; i < ps; i++) {
        if (plain[i] > 64 && plain[i] < 91)
            plain[i] += 32;
    }
}

int removeSpaces(char* plain, int ps)
{
    int i, count = 0;
    for (i = 0; i < ps; i++)
        if (plain[i] != ' ')
            plain[count++] = plain[i];
    plain[count] = '\0';
    return count;
}

void generateKeyTable(char key[], int ks, char keyT[5][5])
{
    int i, j, k, flag = 0;
    int dicty[26] = { 0 };
    for (i = 0; i < ks; i++) {
        if (key[i] != 'j')
            dicty[key[i] - 97] = 2;
    }

    dicty['j' - 97] = 1;

    i = 0;
    j = 0;

    for (k = 0; k < ks; k++) {
        if (dicty[key[k] - 97] == 2) {
            dicty[key[k] - 97] -= 1;
            keyT[i][j] = key[k];
            j++;
            if (j == 5) {
                i++;
                j = 0;
            }
        }
    }

    for (k = 0; k < 26; k++) {
        if (dicty[k] == 0) {
            keyT[i][j] = (char)(k + 97);
            j++;
            if (j == 5) {
                i++;
                j = 0;
            }
        }
    }
}

void search(char keyT[5][5], char a, char b, int arr[])
{
    int i, j;

    if (a == 'j')
        a = 'i';
    else if (b == 'j')
        b = 'i';

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (keyT[i][j] == a) {
                arr[0] = i;
                arr[1] = j;
            }
            else if (keyT[i][j] == b) {
                arr[2] = i;
                arr[3] = j;
            }
        }
    }
}

int mod5(int a) { return (a % 5); }

int prepare(char str[], int ptrs)
{
    if (ptrs % 2 != 0) {
        str[ptrs++] = 'z';
        str[ptrs] = '\0';
    }
    return ptrs;
}

void encrypt(char str[], char keyT[5][5], int ps)
{
    int i, a[4];

    for (i = 0; i < ps; i += 2) {
        search(keyT, str[i], str[i + 1], a);
        if (a[0] == a[2]) {
            str[i] = keyT[a[0]][mod5(a[1] + 1)];
            str[i + 1] = keyT[a[0]][mod5(a[3] + 1)];
        }
        else if (a[1] == a[3]) {
            str[i] = keyT[mod5(a[0] + 1)][a[1]];
            str[i + 1] = keyT[mod5(a[2] + 1)][a[1]];
        }
        else {
            str[i] = keyT[a[0]][a[3]];
            str[i + 1] = keyT[a[2]][a[1]];
        }
    }
}

void encryptByPlayfairCipher(char str[], char key[])
{
    char ps, ks, keyT[5][5];

    ks = strlen(key);
    ks = removeSpaces(key, ks);
    toLowerCase(key, ks);

    ps = strlen(str);
    toLowerCase(str, ps);
    ps = removeSpaces(str, ps);

    ps = prepare(str, ps);

    generateKeyTable(key, ks, keyT);

    encrypt(str, keyT, ps);
}

void decrypt(char str[], char keyT[5][5], int ps)
{
    int i, a[4];
    for (i = 0; i < ps; i += 2) {
        search(keyT, str[i], str[i + 1], a);
        if (a[0] == a[2]) {
            str[i] = keyT[a[0]][mod5(a[1] - 1)];
            str[i + 1] = keyT[a[0]][mod5(a[3] - 1)];
        }
        else if (a[1] == a[3]) {
            str[i] = keyT[mod5(a[0] - 1)][a[1]];
            str[i + 1] = keyT[mod5(a[2] - 1)][a[1]];
        }
        else {
            str[i] = keyT[a[0]][a[3]];
            str[i + 1] = keyT[a[2]][a[1]];
        }
    }
}

void decryptByPlayfairCipher(char str[], char key[])
{
    char ps, ks, keyT[5][5];

    ks = strlen(key);
    ks = removeSpaces(key, ks);
    toLowerCase(key, ks);

    ps = strlen(str);
    toLowerCase(str, ps);
    ps = removeSpaces(str, ps);

    generateKeyTable(key, ks, keyT);

    decrypt(str, keyT, ps);
}

int main()
{
    while (true)
    {
        int choicemain;

        do {
            cout << "\nwelcome to computer security project \nPlayPhair[1]\nAffine Cipher[2]\nto count the frequency of the letters [A-I-O-T-E] and their percentage of the whole paragraph[3]\n";
            cin >> choicemain;

            if (choicemain < 1 || choicemain > 3) {
                cout << "please make a valid choice\n" << endl;
                cout << "welcome to computer security project \nPlayPhair[1]\nAffine Cipher[2]\nto count the frequency of the letters [A-I-O-T-E] and their percentage of the whole paragraph[3]";
            }
        } while (choicemain < 1 || choicemain > 3);

        if (choicemain == 1)
        {
            int ChoicePlayfair;
            int PFchoice;
            char str[SIZE], key[SIZE];
            do {

                cout << "welcome to the playfair cipher...\n";
                cout << "encryption[1]\ndecryption[2]";
                cin >> PFchoice;

                if (PFchoice < 1 || PFchoice > 2) {
                    cout << "please choose a valid choice \n";
                    cout << "welcome to the playfair cipher...";
                    cout << "encryption[1]\ndecryption[2]";
                }
            } while (PFchoice < 1 || PFchoice > 2);

            if (PFchoice == 1) {

                cout << "\nplease enter the plaintext: ";
                cin >> str;
                cout << "Plain text: " << str << "\n";
                cout << "\nplease enter the key: ";
                cin >> key;
                cout << "Key text: " << key << "\n";
                encryptByPlayfairCipher(str, key);
                cout << "Cipher text: " << str << "\n";
                cout << "\n---------------------------------------------------------------";
            }
            else if (PFchoice == 2)
            {
                char strdec[SIZE], keydec[SIZE];

                cout << "\nplease enter the ciphertext: ";
                cin >> strdec;
                cout << "Plain text: " << strdec << endl;

                cout << "\nplease enter the key: ";
                cin >> keydec;
                cout << "Key Text: " << keydec << endl;

                decryptByPlayfairCipher(strdec, keydec);

                cout << "Deciphered text: " << strdec << endl;
                cout << "\n---------------------------------------------------------------";

            }
        }

        if (choicemain == 2)
        {
            int AFchoice;
            do {

                cout << "welcome to the Affine cipher...\n";
                cout << "encryption[1]\ndecryption[2]\n";
                cin >> AFchoice;

                if (AFchoice < 1 || AFchoice > 2) {
                    cout << "please choose a valid choice \n";
                    cout << "welcome to the Affine cipher...\n";
                    cout << "encryption[1]\ndecryption[2]\n";
                }
            } while (AFchoice < 1 || AFchoice > 2);


            if (AFchoice == 1)
            {
                string msge;
                int keyae, keybe;
                cout << "Enter the message: ";
                cin.ignore();
                getline(cin, msge);
                cout << "Enter key A: ";
                cin >> keyae;
                cout << "Enter key B: ";
                cin >> keybe;
                string cipherText = encryptMessage(msge, keyae, keybe);
                cout << "plaintext is : " << msge;
                cout << "\nEncrypted Message is : " << cipherText << endl;
                cout << "\n---------------------------------------------------------------";

            }

            else if (AFchoice == 2)
            {
                string msgd;
                int keyad, keybd;
                cout << "Enter the message: ";
                cin.ignore();
                getline(cin, msgd);
                cout << "Enter key A: ";
                cin >> keyad;
                cout << "Enter key B: ";
                cin >> keybd;
                cout << "ciphertext is : " << msgd;
                cout << "\nDecrypted Message is: " << decryptCipher(msgd, keyad, keybd);
                cout << "\n---------------------------------------------------------------";
            }

        }

        if (choicemain == 3)
        {
            string para;
            int a = 0, i = 0, o = 0, t = 0, e = 0;
            double aP, iP, oP, tP, eP;
            int TotalLength = 0;
            cout << "please enter the paragraph: ";
            cin.ignore();
            getline(cin, para);


            transform(para.begin(), para.end(), para.begin(), ::tolower);
            for (int Z = 0; Z < para.size(); Z++)
            {

                if (para[Z] != ' ')
                {

                    TotalLength++;
                    switch (para[Z])
                    {
                    case 'a':
                        a++;
                        break;
                    case 'i':
                        i++;
                        break;
                    case 'o':
                        o++;
                        break;
                    case 't':
                        t++;
                        break;
                    case 'e':
                        e++;
                        break;
                    }



                }

            }
            if (TotalLength > 0)
            {

                aP = (a * 100) / TotalLength;
                iP = (i * 100) / TotalLength;
                oP = (o * 100) / TotalLength;
                eP = (e * 100) / TotalLength;
                tP = (t * 100) / TotalLength;


                cout << "\nNumber of Occurrences of the Letter [A] = " << a << " Times and That equals: " << aP << "%";
                cout << "\nNumber of Occurrences of the Letter [E] = " << e << " Times and That equals: " << eP << "%";
                cout << "\nNumber of Occurrences of the Letter [I] = " << i << " Times and That equals: " << iP << "%";
                cout << "\nNumber of Occurrences of the Letter [T] = " << t << " Times and That equals: " << tP << "%";
                cout << "\nNumber of Occurrences of the Letter [O] = " << o << " Times and That equals: " << oP << "%";
                cout << "\n---------------------------------------------------------------";
            }
            else
            {
                cout << "\nparagraph is empty";
            }


        }

    }


    return 0;
}


#include <iostream>
#include <string>
#include<vector>
#include<fstream>

using namespace std;

const string FileName1 = "bank.txt";

struct stCielntData
{
	string AcountNum = "";
	string PinCode = "";
	string Name = "";
	string Phone = "";
	double AccountBalance = 0;
	bool MarkToDelet = 0;
};

stCielntData clint;
enum enMainMenueOption
{
	eQuickWhithdrow = 1, eNormalWithdrwo = 2, eDipost = 3, eCheckBalance = 4, eLougout = 5
};
void ShowMainMenueScreen();

void login();
void GoBackToMainMenu()
{
	cout << "\n\n\n=======================================\n";
	cout << "pres any key to go back to main screen";
	system("pause>0");

	system("cls");

	ShowMainMenueScreen();

	
}
void FormatingScreen(short x)
{
	cout << "----------------------------------\n";
	switch (x)
	{
	case 1:
	{
		cout << "\tLogin Screen";
		break;
	}
	case 2:
	{
		cout << "\tWuthDrwo Screen";
	}

	}
	cout << "\n----------------------------------\n";

}

vector <string> SplitString(string s, string dilim)
{
	vector<string>vs;
	short pos1 = 0;
	string sWorde;

	while ((pos1 = s.find(dilim)) != std::string::npos)
	{
		//std::string::npos
		sWorde = s.substr(0, pos1);
		if (sWorde != "")
			vs.push_back(sWorde);

		s.erase(0, pos1 + dilim.length());

	}
	if (s != "")
		vs.push_back(s);

	return vs;
}

stCielntData ConvertLineToRecord(string s, string delim = "#//#")
{
	stCielntData clint;
	vector<string>vs;

	vs = SplitString(s, delim);


	clint.AcountNum = vs[0];
	clint.PinCode = vs[1];
	clint.Name = vs[2];
	clint.Phone = vs[3];
	clint.AccountBalance = stod(vs[4]);//cast string to double

	return clint;
}
string ConvertDataToLine(stCielntData& CielntData, string seperator = "#//#")
{
	string s = "";
	s = CielntData.AcountNum + seperator;
	s += CielntData.PinCode + seperator;
	s += CielntData.Name + seperator;
	s += CielntData.Phone + seperator;
	s += to_string(CielntData.AccountBalance);
	return s;
}
void LoadVectorToFile(vector<stCielntData>& vs)
{
	fstream ATM;
	string clint = "";

	ATM.open(FileName1, ios::out);
	if (ATM.is_open())
	{
		for (stCielntData x : vs)
		{
			clint = ConvertDataToLine(x);

			ATM << clint << "\n";

		}
		ATM.close();
	}
}
vector <stCielntData> LoadCleintsDataFromFile(string FileName)
{
	vector< stCielntData> vClint;

	fstream ATM;
	ATM.open(FileName, ios::in);

	if (ATM.is_open())
	{
		string line;
		stCielntData stClint;

		while (getline(ATM, line))
		{
			stClint = ConvertLineToRecord(line);
			vClint.push_back(stClint);
		}
		ATM.close();
	}

	return vClint;

}
bool Sertch(string AcountNum, string PinCode, stCielntData& stClint)
{
	vector< stCielntData> vClint = LoadCleintsDataFromFile(FileName1);

	for (stCielntData x : vClint)
	{
		if (x.AcountNum == AcountNum&&x.PinCode== PinCode)
		{
			stClint = x;
			return 1;
		}
	}
	return 0;
}


short ReadChois()
{
	short x = 0;
	cout << "\nchoose what do you want to do ? [from 1 to 5] ";
	cin >> x;

	return x;
}
void ShowCheckBalance()
{

	cout << "Your Balanc is : " << clint.AccountBalance;

}
short ReadWithdrowOption()
{
	short x = 0;
	cout << "\nchoose what do you want to do ? [from 1 to 8] ";
	cin >> x;

	return x;
}
int Whithdrow(int withdrow)
{
	switch (withdrow)
	{
	case 1:
		return 20;
	case 2:
		return 50;
	case 3:
		return 100;
	case 4:
		return 200;
	case 5:
		return 400;
	case 6:
		return 600;
	case 7:
		return 800;
	case 800:
		return 1000;
	}

}
void QuickWhithdrow(int withdrow)
{
	vector< stCielntData> vs = LoadCleintsDataFromFile(FileName1);
	int whd = Whithdrow(withdrow);
	if (whd < clint.AccountBalance)
	{
		for (stCielntData& c : vs)
		{
			if (c.AcountNum == clint.AcountNum)
			{
				c.AccountBalance -= whd;
				clint = c;
			}
		}

	}
	else
		cout << "your balance not enfgh";

	LoadVectorToFile(vs);
}
int ReadWithdrow()
{
	short x = 0;
	cout << "\nenter a number to withdrow ";
	cin >> x;

	return x;
}
void NormalWithdrwo()
{
	ShowCheckBalance();
	vector< stCielntData> vs = LoadCleintsDataFromFile(FileName1);
	int whd = ReadWithdrow();
	if (whd < clint.AccountBalance)
	{
		for (stCielntData& c : vs)
		{
			if (c.AcountNum == clint.AcountNum)
			{
				c.AccountBalance -= whd;
				clint = c;
			}
		}

	}
	else
		cout << "your balance not enfgh";

	LoadVectorToFile(vs);
}
void ShowQuickWhithdrow()
{
	system("cls");

	cout << "====================================\n";
	cout << "\tQuick Whithdrow Screen";
	cout << "\n====================================\n";
	cout << "[1] 20  \t[2] 50\n";
	cout << "[3] 100 \t[4] 200\n";
	cout << "[5] 400 \t[6] 600\n";
	cout << "[7] 800 \t[2] 1000\n";
	cout << "\t[9] Exit\n\n";

	ShowCheckBalance();
	QuickWhithdrow(ReadWithdrow());

}

void ShwoNormalWithdrwo()
{
	FormatingScreen(2);
	NormalWithdrwo();

}

int ReadNumToDeposit()
{
	short x = 0;
	cout << "\nenter number to deposit  ";
	cin >> x;

	return x;
}
void ShowDeposit()
{
	int NumToDeposit = ReadNumToDeposit();
	vector< stCielntData> vs = LoadCleintsDataFromFile(FileName1);
	

		for (stCielntData& c : vs)
		{
			if (c.AcountNum == clint.AcountNum)
			{
				c.AccountBalance += NumToDeposit;
				clint = c;
			}
		}

	LoadVectorToFile(vs);
}
void MainMenue(enMainMenueOption MainMenueOption)
{
	switch (MainMenueOption)
	{
	case eQuickWhithdrow:
		system("cls");
		ShowQuickWhithdrow();
		GoBackToMainMenu();
		break;
	case eNormalWithdrwo:
		system("cls");
		ShwoNormalWithdrwo();
		GoBackToMainMenu();
		break;
	case eDipost:
		system("cls");
		 ShowDeposit();
		GoBackToMainMenu();
		break;
	case eCheckBalance:
		ShowCheckBalance();
		GoBackToMainMenu();
		break;
	case eLougout:
		system("cls");

		login();
		break;
	default:
		break;
	}
}
void ShowMainMenueScreen()
{
	system("cls");
	cout << "\n==============================================";
	cout << "\t\t ATM Main Menue Screen\n";
	cout << "\n==============================================\n";
	cout << "\n[1] Quick Whithdrow ";
	cout << "\n[2] Normal Withdrwo";
	cout << "\n[3] Dipost ";
	cout << "\n[4] Check Balance";
	cout << "\n[5] Lougout\n";
	cout << "\n==============================================\n";

	MainMenue(enMainMenueOption(ReadChois()));
	system("cls");

}

void login()
{
	FormatingScreen(1);

	string UserName = "";
	string PinCode = "";
	bool LoginFaild = false;

	char x = 'y';
	do {

		system("cls");
		FormatingScreen(1);

		if (LoginFaild)
			cout << "error 404\n";

		cout << "\n\nenter acount number : ";
		cin >> UserName;
		cout << "\ninter the pin code : ";
		cin >> PinCode;

		LoginFaild = !Sertch(UserName, PinCode,clint);

	} while (LoginFaild);
	ShowMainMenueScreen();


}
//a2344#//#01001
int main()
{
	login();
}
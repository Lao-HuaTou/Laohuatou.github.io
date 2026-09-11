#include <bits/stdc++.h>
using namespace std;

class configue
{
private:
	configue()
	{
		data = 0;
	}
	int data;

public:
	static configue& get()
	{
		static configue a;
		return a;
	}
	int getdata()
	{
		return data;
	}
	void set(int m)
	{
		data = m;
	}
	configue(const configue &other) = delete;
	configue operator=(const configue &) = delete;
};
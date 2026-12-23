#include <iostream>
#include <Windows.h>

#include <fcntl.h> 
#include <io.h>  
int main() {
	_setmode(_fileno(stdin), _O_U16TEXT);
	_setmode(_fileno(stdout), _O_U16TEXT);

	int planesArr[2][3]
	{
		{ 750, 1500, 2000 },
		{ 1000, 2000, 3000 }
	};
	int fuelRates[2][3]
	{
		{1, 4, 7},
		{2, 4, 6}
	};

	int fuel[2]{ 300, 1000 };
	int dopfuel = 100;
	int choose;
	int AB;
	int BC;
	int massa;
	int Rates;
	int FinalFuel;

	std::cout << "Введите номер самолета 1 или 2";
	std::cin >> choose;
	choose = choose - 1;
	std::cout << "Введите растояние от А до В";
	std::cin >> AB;
	std::cout << "Введите растояние от BC";
	std::cin >> BC;
	
	std::cout << "Введите Массу груза";
	std::cin >> massa;
	//какой расход топлива
	if (massa > planesArr[choose][2])
	{
		std::cout << "Масса груза превышает максимальную грузоподьемность";
		return 0;
	}
	else if (massa < planesArr[choose][0])
	{
		Rates = 0;
	}
	else if (planesArr[choose][1] > massa> planesArr[choose][0])
	{
		Rates = 1;
	}
	else
	{
		Rates = 2;
	}

	//может ли долететь
	if ((fuel[choose] + dopfuel < AB * fuelRates[choose][Rates]) || (fuel[choose]<BC* fuelRates[choose][Rates]))
	{
		std::cout << "не может лететь по этому маршруту";
		return 0;
	}
	int fuelOst = fuel[choose] - AB * fuelRates[choose][Rates] + dopfuel;
	if (fuelOst > fuel[choose])
	{
		fuelOst = fuel[choose];
	}
	if (BC * fuelRates[choose][Rates] > fuelOst)
	{
		FinalFuel = BC * fuelRates[choose][Rates] - fuelOst;
	}
	else
	{
		FinalFuel = 0;
	}
	std::cout << "В пункте B нужно заправить " << FinalFuel << " литров топилва";
	return 0;
}

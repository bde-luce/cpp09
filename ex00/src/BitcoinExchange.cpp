/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bde-luce <bde-luce@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 15:31:35 by bde-luce          #+#    #+#             */
/*   Updated: 2026/05/28 12:36:29 by bde-luce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/BitcoinExchange.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>

bool	BitcoinExchange :: check_date_range(int year, int month, int day) const
{
	bool 	valid = true;
	int month_30[4] = {4, 6, 9, 11};
	
	if (month == 0 || month > 12)
		valid = false;
	else if (day == 0 || day > 31)
		valid = false;
	else if (std :: find(month_30, month_30 + 4, month) != (month_30 + 4) && day > 30)
		valid = false;
	else if (month == 2 && ((day > 29) || (year % 4 != 0 && day > 28)))
		valid = false;

	return (valid);
}

bool	BitcoinExchange :: validate_date(const std :: string& year, const std :: string& month, const std :: string& day) const
{
	std :: string	date[3] = {year, month, day};
	unsigned long	size[3] = {4, 2, 2};
	
	for (int i = 0; i < 3; i++)
	{
		for (size_t j = 0; j < date[i].size(); j++)
		{
			if (!std :: isdigit(date[i][j]))
				return (false);
		}
		if (date[i].size() != size[i])
			return (false);
	}
	
	int int_year = std :: atoi(year.c_str());
	int int_month = std :: atoi(month.c_str());
	int int_day = std :: atoi(day.c_str());

	return (check_date_range(int_year, int_month, int_day));
}

bool	BitcoinExchange :: parse_date(const std :: string& date) const
{
	size_t pos = date.find("-");
	if (pos == std :: string :: npos)
		return (false);
	std :: string year = date.substr(0, pos);
	std :: string month_day = date.substr(pos + 1);

	pos = month_day.find("-");
	if (pos == std :: string :: npos)
		return (false);
	std :: string month = month_day.substr(0, pos);
	std :: string day = month_day.substr(pos + 1);

	return (validate_date(year, month, day));
}

bool	BitcoinExchange :: is_int_or_float(const std :: string& value) const
{
	bool		has_point = false;
	size_t		initial_index = 0;
	
	if (value.empty())
		return (false);

	if (value[0] == '-')
	{
		if (value.size() == 1)
			return (false);
		initial_index = 1;
	}
		
	for (size_t i = initial_index; i < value.size(); i++)
	{
		if (value[i] == '.')
		{
			if (has_point == true || i == initial_index || i + 1 == value.size())
				return (false);
			has_point = true;
		}
		else if (!std :: isdigit(value[i]))
			return (false);
	}
	return (true);
}

double	BitcoinExchange :: parse_value(const std :: string& value) const
{
	if (!is_int_or_float(value))
	{
		std :: cerr << "Error: not a valid value.\n";
		return (-1);
	}
	
	double nbr = atof(value.c_str());
	if (nbr < 0)
	{
		std :: cerr << "Error: not a positive number.\n";
		return (-1);
	}
	if (nbr > 1000)
	{
		std :: cerr << "Error: too large a number.\n";
		return (-1);
	}

	return (nbr);
}

double	BitcoinExchange :: parse_line(const std :: string& line, std :: string& date, std :: string& value) const
{
	size_t pos = line.find(" | ");
	if (pos == std :: string :: npos)
	{
		std :: cerr << "Error: bad input => " << line << "\n";
		return (-1);
	}
	date = line.substr(0, pos);
	value = line.substr(pos + 3);

	if (!parse_date(date))
	{
		std :: cerr << "Error: bad input => " << line << "\n";
		return (-1);
	}

	double nbr_value = parse_value(value);

	if (nbr_value < 0)
		return (-1);

	return (nbr_value);
}

double	BitcoinExchange :: get_btc_value(const std :: string& date) const
{
	std :: map <std :: string, double> :: const_reverse_iterator it;
	std :: map <std :: string, double> :: const_iterator pos = m_database.find(date);
	
	if (pos != m_database.end())
		return (pos->second);
	
	for (it = m_database.rbegin(); it != m_database.rend(); it++)
	{
		if (date > it->first)
			return (it->second);
	}
	
	return (m_database.begin()->second);
}

BitcoinExchange :: BitcoinExchange()
	: m_database()
{
	
}

BitcoinExchange :: BitcoinExchange(const BitcoinExchange& other)
	: m_database (other.m_database)
{
	
}

BitcoinExchange& BitcoinExchange :: operator=(const BitcoinExchange& other)
{
	if (this != &other)
		m_database = other.m_database;
		
	return (*this);
}

BitcoinExchange :: ~BitcoinExchange()
{
	
}

int	BitcoinExchange :: make_data_map()
{
	std :: ifstream file ("data.csv");
	if (!file.is_open())
	{
		std :: cerr << "Error: could not open file \'data.csv\'.\n";
		return (0);
	}
	std :: string line;
	getline(file, line);
	while (getline(file, line))
	{
		size_t pos = line.find(",");
		if (pos == std::string::npos)
    		continue;
		std :: string date = line.substr(0, pos);
		double rate = atof(line.substr(pos + 1).c_str());
		m_database[date] = rate;
	}
	
	return (1);
}

void	BitcoinExchange :: process_input_file(std::ifstream& file) const
{
	std :: string line;
	std :: string date;
	std :: string value;

	while (getline(file, line))
	{
		double nbr_value = parse_line(line, date, value);

		if (nbr_value == -1)
			continue;

		std :: cout << date << " => " << value << " = "
			<< get_btc_value(date) * nbr_value << "\n";
	}
}
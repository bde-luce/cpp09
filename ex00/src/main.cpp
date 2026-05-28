/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bde-luce <bde-luce@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 15:31:40 by bde-luce          #+#    #+#             */
/*   Updated: 2026/05/28 12:34:40 by bde-luce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/BitcoinExchange.hpp"

#include <iostream>
#include <fstream>

bool	open_input_file(int argc, char **argv, std::ifstream& file)
{
	if (argc != 2)
	{
		std :: cerr << "Error: could not open file.\n";
		return (false);
	}
	file.open(argv[1]);
	if (!file.is_open())
	{
		std :: cerr << "Error: could not open file.\n";
		return (false);
	}
	return (true);
}

bool	check_input_header(std::ifstream& file)
{
	std :: string line;

	if (!getline(file, line))
	{
		std :: cerr << "Error: empty file.\n";
		return (false);
	}
	if (line != "date | value")
	{
		std :: cerr << "Error: 1st line of file must be 'date | value'.\n";
		return (false);
	}
	return (true);
}

int	main(int argc, char **argv)
{
	std::ifstream	file;
	BitcoinExchange	btc;

	if (!open_input_file(argc, argv, file))
		return (1);

	if (!check_input_header(file))
		return (1);

	if (!btc.make_data_map())
		return (1);

	btc.process_input_file(file);

	return (0);
}
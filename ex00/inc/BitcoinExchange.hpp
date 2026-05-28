/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bde-luce <bde-luce@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/13 15:31:24 by bde-luce          #+#    #+#             */
/*   Updated: 2026/05/22 16:28:51 by bde-luce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <fstream>
#include <map>
#include <string>

class BitcoinExchange
{
	std :: map <std :: string, double> m_database;

	bool	check_date_range(int year, int month, int day) const;
	bool	validate_date(const std :: string& year, const std :: string& month, const std :: string& day) const;
	bool	parse_date(const std :: string& date) const;
	
	bool	is_int_or_float(const std :: string& value) const;
	double	parse_value(const std :: string& value) const;
	
	double	parse_line(const std :: string& line, std :: string& date, std :: string& value) const;
	double	get_btc_value(const std :: string& date) const;

	public:

	BitcoinExchange();
	BitcoinExchange(const BitcoinExchange& other);
	BitcoinExchange& operator=(const BitcoinExchange& other);
	~BitcoinExchange();

	int		make_data_map();
	void	process_input_file(std::ifstream& file) const;
};

#endif
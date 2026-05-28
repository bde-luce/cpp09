/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bde-luce <bde-luce@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/27 15:21:48 by bde-luce          #+#    #+#             */
/*   Updated: 2026/05/28 12:50:36 by bde-luce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/PmergeMe.hpp"

#include <iostream>

int	main(int argc, char **argv)
{
	PmergeMe sorter;
	
	if (argc < 2)
	{
		std::cerr << "Error\nUsage: ./PmergeMe <positive integer sequence>\n";
		return (1);
	}
	if (!sorter.parse_input(argv + 1))
	{
		std::cerr << "Error\n";
		return (1);
	}
	sorter.sort(argv + 1);

	return (0);
}
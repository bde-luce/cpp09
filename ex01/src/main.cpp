/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bde-luce <bde-luce@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 13:17:01 by bde-luce          #+#    #+#             */
/*   Updated: 2026/05/25 17:37:12 by bde-luce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/RPN.hpp"

#include <iostream>

int	main(int argc, char **argv)
{	
	RPN rpn;
	
	if (argc != 2)
	{
		std :: cerr << "Error\nUsage: ./RPN <RPN expression>\n";
		return (1);
	}
	
	if (rpn.calculate(argv[1]))
	{
		std :: cout << rpn.get_result() << "\n";
		return (0);
	}
	std :: cerr << "Error\n";
	return (1);
}
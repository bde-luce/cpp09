/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bde-luce <bde-luce@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/25 13:16:53 by bde-luce          #+#    #+#             */
/*   Updated: 2026/05/28 12:45:09 by bde-luce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/RPN.hpp"

#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

RPN :: RPN()
	: m_result ()
{
	
}

RPN :: RPN(const RPN& other)
	: m_result (other.m_result)
{
	
}

RPN& RPN :: operator=(const RPN& other)
{
	if (this != &other)
		m_result = other.m_result;

	return (*this);
}

RPN :: ~RPN()
{
	
}

static bool	is_operator(char c)
{
	return (c == '+' || c == '-' || c == '*' || c == '/');
}

static int	operation(int operand_1, int operand_2, char op_symbol)
{
	if (op_symbol == '+')
		return (operand_1 + operand_2);
	if (op_symbol == '-')
		return (operand_1 - operand_2);
	if (op_symbol == '*')
		return (operand_1 * operand_2);
	return (operand_1 / operand_2);
}

bool	RPN :: calculate(const std :: string& expr)
{	
	std :: stringstream ss(expr);
	std :: string token;

	while (ss >> token)
	{
		if (token.size() != 1)
			return (false);
		if (std :: isdigit(token[0]))
			m_result.push(token[0] - '0');
		else if (is_operator(token[0]))
		{
			if (m_result.size() < 2)
				return (false);
			int operand_2 = m_result.top();
			m_result.pop();
			int operand_1 = m_result.top();
			m_result.pop();
			if (operand_2 == 0 && token[0] == '/')
				return (false);
			m_result.push(operation(operand_1, operand_2, token[0]));
		}
		else
			return (false);
	}
	if (m_result.size() != 1)
		return (false);
	return (true);
}

int	RPN :: get_result() const
{
	return (m_result.top());
}
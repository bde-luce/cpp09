/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bde-luce <bde-luce@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/27 15:21:37 by bde-luce          #+#    #+#             */
/*   Updated: 2026/05/27 21:22:50 by bde-luce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <deque>
#include <vector>

class PmergeMe
{
	std :: vector<int>	m_vector_seq;
	std :: deque<int>	m_deque_seq;

	std::vector<int>	vector_sort(const std::vector<int>& arr);
	std::deque<int>		deque_sort(const std::deque<int>& arr);

	public:

	PmergeMe();
	PmergeMe(const PmergeMe& other);
	PmergeMe& operator=(const PmergeMe& other);
	~PmergeMe();
	

	bool	parse_input(char **sequence);
	void	sort(char **sequence);
};

#endif
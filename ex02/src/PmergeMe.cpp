/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bde-luce <bde-luce@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/27 15:21:44 by bde-luce          #+#    #+#             */
/*   Updated: 2026/05/27 21:29:43 by bde-luce         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/PmergeMe.hpp"

#include <algorithm>
#include <cctype> 
#include <cstdlib>
#include <deque>
#include <iostream>
#include <string>
#include <sys/time.h>
#include <vector>
#include <utility>

PmergeMe :: PmergeMe()
	: m_vector_seq (), m_deque_seq ()
{

}

PmergeMe :: PmergeMe(const PmergeMe& other)
	: m_vector_seq (other.m_vector_seq), m_deque_seq (other.m_deque_seq)
{
	
}

PmergeMe& PmergeMe :: operator=(const PmergeMe& other)
{
	if (this != &other)
	{
		m_vector_seq = other.m_vector_seq;
		m_deque_seq = other.m_deque_seq;
	}

	return (*this);
}

PmergeMe :: ~PmergeMe()
{
	
}

bool	PmergeMe :: parse_input(char **sequence)
{
	for (int i = 0; sequence[i]; i++)
	{
		std :: string arg(sequence[i]);
		if (arg.empty())
			return (false);
		for (int j = 0; arg[j]; j++)
		{
			if (!std :: isdigit(arg[j]))
				return (false);
		}
		long nbr = atol(arg.c_str());
		if (nbr <= 0 || nbr > 2147483647)
			return (false);

		m_vector_seq.push_back(static_cast<int>(nbr));
		m_deque_seq.push_back(static_cast<int>(nbr));
	}
	return (true);
}

static void	print_before(char **sequence)
{
	int i;
	
	std :: cout << "Before: ";
	for (i = 0; sequence[i] && i < 5; i++)
		std :: cout << sequence[i] << " ";
	if (sequence[i])
		std :: cout << "[...]";
	std :: cout << "\n";
}

static void	print_after(const std :: vector<int>& sequence)
{
	size_t i;
	
	std :: cout << "After: ";
	for (i = 0; i < sequence.size() && i < 5; i++)
		std :: cout << sequence[i] << " ";
	if (i < sequence.size())
		std :: cout << "[...]";
	std :: cout << "\n";
}

static double	get_time_microseconds(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return (time.tv_sec * 1000000.0 + time.tv_usec);
}

static std::vector<size_t>	create_jacob_order(size_t size)
{
	std::vector<size_t> order;

	if (size == 0)
		return (order);

	order.push_back(0);

	size_t jacob_prev = 1;
	size_t jacob_curr = 3;

	while (jacob_prev < size)
	{
		size_t limit = std::min(jacob_curr, size);

		for (size_t i = limit; i > jacob_prev; i--)
			order.push_back(i - 1);

		size_t jacob_next = jacob_curr + 2 * jacob_prev;
		jacob_prev = jacob_curr;
		jacob_curr = jacob_next;
	}
	return (order);
}

static void	create_vector_pairs(const std::vector<int>& arr, std::vector< std::pair<int, int> >& pairs, bool& odd, int& odd_left)
{
	size_t i;

	for (i = 0; i + 1 < arr.size(); i += 2)
		pairs.push_back(std::make_pair(std::max(arr[i], arr[i + 1]), std::min(arr[i], arr[i + 1])));

	if (arr.size() % 2 != 0)
	{
		odd = true;
		odd_left = arr[i];
	}
}

static void	build_vector_chains(const std::vector< std::pair<int, int> >& pairs, std::vector<int>& main_chain, std::vector<int>& pends)
{
	for (size_t i = 0; i < pairs.size(); i++)
	{
		main_chain.push_back(pairs[i].first);
		pends.push_back(pairs[i].second);
	}
}

static void	insert_vector_pends(std::vector<int>& main_chain, const std::vector<int>& pends, bool odd, int odd_left)
{
	std::vector<size_t> order = create_jacob_order(pends.size());
	std::vector<int>::iterator pos;

	for (size_t i = 0; i < order.size(); i++)
	{
		pos = std::lower_bound(main_chain.begin(), main_chain.end(),pends[order[i]]);
		main_chain.insert(pos, pends[order[i]]);
	}

	if (odd)
	{
		pos = std::lower_bound(main_chain.begin(), main_chain.end(), odd_left);
		main_chain.insert(pos, odd_left);
	}
}

std::vector<int>	PmergeMe :: vector_sort(const std::vector<int>& arr)
{
	std::vector< std::pair<int, int> > pairs;
	std::vector<int> main_chain;
	std::vector<int> pends;
	bool odd = false;
	int odd_left = 0;

	create_vector_pairs(arr, pairs, odd, odd_left);

	std::sort(pairs.begin(), pairs.end());

	build_vector_chains(pairs, main_chain, pends);

	insert_vector_pends(main_chain, pends, odd, odd_left);

	return (main_chain);
}

static void	create_deque_pairs(const std::deque<int>& arr, std::deque<std::pair<int, int> >& pairs, bool& odd, int& odd_left)
{
	size_t i;

	for (i = 0; i + 1 < arr.size(); i += 2)
		pairs.push_back(std::make_pair(std::max(arr[i], arr[i + 1]), std::min(arr[i], arr[i + 1])));

	if (arr.size() % 2 != 0)
	{
		odd = true;
		odd_left = arr[i];
	}
}

static void	build_deque_chains(const std::deque<std::pair<int, int> >& pairs, std::deque<int>& main_chain, std::deque<int>& pends)
{
	for (size_t i = 0; i < pairs.size(); i++)
	{
		main_chain.push_back(pairs[i].first);
		pends.push_back(pairs[i].second);
	}
}

static void	insert_deque_pends(std::deque<int>& main_chain, const std::deque<int>& pends, bool odd, int odd_left)
{
	std::vector<size_t> order = create_jacob_order(pends.size());
	std::deque<int>::iterator pos;

	for (size_t i = 0; i < order.size(); i++)
	{
		pos = std::lower_bound(main_chain.begin(), main_chain.end(),pends[order[i]]);
		main_chain.insert(pos, pends[order[i]]);
	}

	if (odd)
	{
		pos = std::lower_bound(main_chain.begin(), main_chain.end(), odd_left);
		main_chain.insert(pos, odd_left);
	}
}

std::deque<int>	PmergeMe :: deque_sort(const std::deque<int>& arr)
{
	std::deque< std::pair<int, int> > pairs;
	std::deque<int> main_chain;
	std::deque<int> pends;
	bool odd = false;
	int odd_left = 0;

	create_deque_pairs(arr, pairs, odd, odd_left);

	std::sort(pairs.begin(), pairs.end());

	build_deque_chains(pairs, main_chain, pends);

	insert_deque_pends(main_chain, pends, odd, odd_left);

	return (main_chain);
}

void	PmergeMe::sort(char **sequence)
{
	double start;
	double end;
	double vector_time;
	double deque_time;

	print_before(sequence);

	start = get_time_microseconds();
	std::vector<int> vector_copy = m_vector_seq;
	std::vector<int> vector_sorted = vector_sort(vector_copy);
	end = get_time_microseconds();
	vector_time = end - start;

	start = get_time_microseconds();
	std::deque<int> deque_copy = m_deque_seq;
	std::deque<int> deque_sorted = deque_sort(deque_copy);
	end = get_time_microseconds();
	deque_time = end - start;

	print_after(vector_sorted);

	std::cout << "Time to process a range of " << m_vector_seq.size()
			  << " elements with std::vector : " << vector_time << " us" << std::endl;

	std::cout << "Time to process a range of " << m_deque_seq.size()
			  << " elements with std::deque : " << deque_time << " us" << std::endl;
}
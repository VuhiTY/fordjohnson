/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nroussel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 15:29:25 by nroussel          #+#    #+#             */
/*   Updated: 2026/01/19 22:31:11 by nroussel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

//constructors
PmergeMe::PmergeMe()
{}
PmergeMe::PmergeMe(std::vector<int>& main)
{ safe_sort(main); }
PmergeMe::PmergeMe(std::deque<int>& main)
{ safe_sort(main); }
PmergeMe::PmergeMe(const PmergeMe& o)
{ (void)o; }
PmergeMe& PmergeMe::operator==(const PmergeMe& o)
{ (void)o; return (*this); }
PmergeMe::~PmergeMe() {}

void PmergeMe::sort(std::vector<int>& main)
{ safe_sort(main); }
void PmergeMe::sort(std::deque<int>& main)
{ safe_sort(main); }

int PmergeMe::f(int n)//FJ max compare
{
    int sum = 0;
    for (int k = 1; k <= n; ++k) {
        double value = (3.0 / 4.0) * k;
        sum += static_cast<int>(ceil(log2(value)));
    }
    return sum;
}

bool PmergeMe::cmp(int a, int b)
{
	ncmp++;
	return (a > b);
}

double PmergeMe::now()
{
    timeval tv;
    gettimeofday(&tv, 0);
    return (tv.tv_sec + tv.tv_usec * 1e-6);
}
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nroussel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 17:03:20 by nroussel          #+#    #+#             */
/*   Updated: 2026/01/19 23:35:18 by nroussel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
#include "../Color/Color.hpp"
#include <sys/time.h>
#include <exception>
#include <iostream>
//#include <fstream>
//#include <cstring>
#include <utility>
#include <vector>
#include <deque>
#include <cerrno>
//#include <string>
//#include <ctime>
#include <cmath>
//#include <stack>
//#include <map>

class PmergeMe
{
	private :
		//amount of comparaison
		int ncmp;

		//utility
		bool	cmp(int a, int b);
		int		f(int n);
		double	now();
		
		//algorithm
		template < template <typename, typename> class Con, typename T, typename Alloc
		> int	binary_search(Con<T, Alloc>& list, T t, int high);
		template < template <typename, typename> class Con, typename T, typename Alloc
		> void	fj(Con<T, Alloc>& main);//Ford-Johnson
		template < template <typename, typename> class Con, typename T, typename Alloc
		> void	safe_sort(Con<T, Alloc>& main);//main
	public :
		//constructor
		PmergeMe();
		PmergeMe(std::vector<int>&);
		PmergeMe(std::deque<int>&);
		PmergeMe(const PmergeMe&);
		PmergeMe& operator==(const PmergeMe&);
		~PmergeMe();

		//function to sort deque and vector (without using template)
		void sort(std::vector<int>&);
		void sort(std::deque<int>&);
};

#include "PmergeMe.tpp"
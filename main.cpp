/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nroussel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 09:28:40 by nroussel          #+#    #+#             */
/*   Updated: 2026/01/19 23:33:46 by nroussel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

bool string_to_int(const std::string& s, int& value)
{
	errno = 0;
    std::stringstream ss(s);
    ss >> value;
    if (errno == ERANGE || std::isinf(value))
        return (0);
    return (!ss.fail() && ss.eof());
}

//./PmergeMe `shuf -i 0-20 -n 21`
//14 3 19 0 8 12 5 17 1 9 6 20 11 4 16 2 18 13 10 7 15
int main(int ac, char **av)
{
	std::vector<int>	v;
	std::deque<int>		d;
	if (ac < 2)
		return (std::cout << C::x << "Expect: ./PmergeMe n1 n2 n3 ..." << std::endl, 1);
	for (int i = 1; i < ac; i++)
	{
		int n = -1;
		if (!string_to_int(av[i], n))
			return (std::cout << "Unexpected input: '" << av[i] << "'" << std::endl, 1);
		v.push_back(n);
		d.push_back(n);
	}
	PmergeMe vsort(v);
	PmergeMe dsort(d);
	return (0);
}
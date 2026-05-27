/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.tpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nroussel <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 15:44:23 by nroussel          #+#    #+#             */
/*   Updated: 2026/01/19 23:37:01 by nroussel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once 

template <typename T>
static void jacob(T& a, T& b)
{
	T ret;
	ret = a * 2 + b;
	a = b;
	b = ret;
	//return (ret);
}

template <typename T>
static void	vect_print(T& main)
{
	if (main.empty())
		return ;
	for (size_t i = 0; i < main.size(); i++)
	{
		std::cout << main[i];
		if (i + 1 < main.size())
			std::cout << " ";
	}
	std::cout << std::endl;
}

template <typename T>
static void	pair_print(T& main)
{
	if (main.empty())
		return ;
	for (size_t i = 0; i < main.size(); i++)
	{
		std::cout << *(main[i].second);
		if (i + 1 < main.size())
			std::cout << " ";
	}
	std::cout << std::endl;
}

template <
    template <typename, typename> class Con,
    typename T,
    typename Alloc
>
int PmergeMe::binary_search(Con<T, Alloc>& list, T t, int high)
{
	int low = 0;
	while (high > low)
	{
		int mid = low + (((high) - (low + 1)) >> 1);
		if (cmp(*(t.second), *(list[mid].second)))//t > list[mid]
		{ low = mid + 1; }
		else
		{ high = mid; }
	}
	return (low);
}

template <
    template <typename, typename> class Con,
    typename T,
    typename Alloc
>
size_t search(Con<T, Alloc>& m, Con<T, Alloc>& who, size_t i, size_t def)
{
	if (i >= who.size())
		return (def);
	T match = who[i];
	for (size_t t = 0; t < m.size(); t++)
	{
		if (match.first == m[t].first)
		{ return (t); }
	}
	return (def);
}

template <
    template <typename, typename> class Con,
    typename T,
    typename Alloc
>
void PmergeMe::fj(Con<T, Alloc>& main)
{
	if (main.size() < 2)
		return ;
	Con<T, Alloc> w;//winner
	Con<T, Alloc> l;//loser
	for (size_t i = 1; i < main.size(); i += 2)//pairs items and compare them
	{
		int c = cmp(*(main[i - 1].second), *(main[i].second));//main[i - 1] > main[i]
		w.push_back(main[i - c]);//big number here
		l.push_back(main[i - 1 + c]);//small here
	}
	if (main.size() % 2 == 1)//catch non paired items
	{ l.push_back(main.back()); }//put in loser

	Con<T, Alloc> r(w);//remains (r is ordered, w keeps pairs)
	fj(r);
	main = r;//prepare main for insertion, r will keep insertion order
	
	size_t a = 1;
	size_t b = 3;
	size_t j = std::min(l.size(), b);//jacobstahl going(-) from b to a
	main.insert(main.begin(), l[search(w, r, 0, 0)]);//insert r[0]'s pair in front
	for (size_t i = 0; i < l.size(); i++)//merge all losers using binary search
	{
		--j;//is now an index
		if (j != 0)//index 0 is already inserted
		{
			T who = l[search(w, r, j, l.size() - 1)];//who will be inserted
			size_t high = search(main, r, j, main.size());//who's pair position (if none, main.size())
			size_t dest = binary_search(main, who, high);//who's destination, between 0 and high
			main.insert(main.begin() + dest, who);//insert who in destination
		}
		if ((j == a && a != 1) || j < a)//when j == a, increase jacobstahl numbers
		{
			jacob(a, b);//2a + b
			j = std::min(l.size(), b);
		}
	}
}

template <
    template <typename, typename> class Con,
    typename T,
    typename Alloc
>
void PmergeMe::safe_sort(Con<T, Alloc>& main)
{
	Con<T, Alloc>			cpy(main);
	Con<std::pair<int, T*>, Alloc> m;
	ncmp = 0;

	if (main.empty())
	{ return ; }// size == 0
	int max = f(main.size());

	//check for negatives
	for (size_t i = 0; i < main.size(); i++)
	{
		if (main[i] < 0)
		{ return ; }//negative
		std::pair<int, T*> tmp(i, &cpy[i]);
		m.push_back(tmp);
	}

	bool	prints = 1;
	//prints
	if (prints)
	{
		std::cout << C::rgb(180, 124, 21) << "Input  : \n" << C::w0;
		vect_print(main);
		std::cout << C::e;
	}
	double start = now();
	fj(m);
	double end = now();
	main.clear();
	for (size_t i = 0; i < m.size(); i++)
	{ main.push_back(*(m[i].second)); }
	if (prints)
	{
		std::cout << C::rgb(151, 143, 80) << "Output : \n" << C::w0;
		vect_print(main);
		std::cout << C::e;
	}

	std::cout << "n(" << main.size() << ")" << C::rgb(41, 27, 196) << "\t[ " << ncmp << " / " << max << " ]" << C::e << " compares\n";
	std::cout << "time\t" << C::rgb(162, 24, 81) << (end - start) * 1e6 << C::e << " µs" ;//number of compares
	for (size_t i = 0; i < main.size(); i++)//check if order is right
	{
		if ((i + 1 < main.size() && main[i] > main[i + 1]) || ncmp > max)
		{
			std::cout << C::x << "\n" << std::endl;
			return ;
		}
	}
	std::cout << C::v << "\n" << std::endl;
}

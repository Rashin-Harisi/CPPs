/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Brain.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabdolho <rabdolho@student.42vienna.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/10 16:49:44 by rabdolho          #+#    #+#             */
/*   Updated: 2026/12/03 14:48:59 by rabdolho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Brain.hpp"

Brain::Brain()
{
    std::cout << "Constructor from Brain Class called" << std::endl;
}

Brain::Brain(const Brain &other)
{
    *this = other;
    std::cout << "Copy from Brain Class called" << std::endl;
    
}

Brain &Brain::operator=(const Brain &other)
{
    if (this != &other)
    {
        for(int i = 0; i < 100 ; i++)
        {
            this->ideas[i] = other.ideas[i];
        }
    }
    std::cout << "Copy operator from Brain Class called" << std::endl;
    return *this;
}

Brain::~Brain()
{
    std::cout << "Destructor from Brain Class called" << std::endl;
}

void Brain::setIdea(int i, std::string idea)
{
    if (i < 0 || i >= 100)
    {
        std::cerr << "Index is out of range\n";
        return;
    }
    ideas[i] = idea;
}

std::string Brain::getIdea(int i) const
{
    if (i < 0 || i >= 100)
    {
        return "Index is out of range";
    }
    return (ideas[i]);
}
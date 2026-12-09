/*!
 * \file ItemFactory.hpp
 * \brief Contains ItemFactory class
*/

#pragma once

#include <iostream>
#include <string>

class CatalogItem;

/*!
 * \brief ItemFactory class, generates CatalogItem object from the string (in which it is stored)
 * \author apaww
 * \version 1.0.0
 * \date 2026-12-08
*/
class ItemFactory {
  public:
    ///! \brief Create an item from the string and return it
    static CatalogItem* create(const std::string& line, std::istream& in);
};

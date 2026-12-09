/*!
 * \file CatalogStorage.hpp
 * \brief Contains abstract CatalogStorage class
*/

#pragma once

#include <string>

class MusicCatalog;

/*!
 * \brief Abstract CatalogStorage class
 * \author apaww
 * \version 1.0.0
 * \date 2026-12-08
 * \warning work in progress
*/
class CatalogStorage {
  public:
    ///! \brief Default destructor
    virtual ~CatalogStorage() = default;

    ///! \brief Save the catalog into the file
    virtual void save(const MusicCatalog& catalog, const std::string& filename) const = 0;

    ///! \brief Load the catalog from the file
    virtual void load(MusicCatalog& catalog, const std::string& filename) const = 0;
};

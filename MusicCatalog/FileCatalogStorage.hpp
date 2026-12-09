/*!
 * \file FileCatalogStorage.hpp
 * \brief Contains FileCatalogStorage class (implementation of CatalogService interface)
*/

#pragma once

#include "CatalogStorage.hpp"

/*!
 * \brief FileCatalogStorage class
 * \author apaww
 * \version 1.0.0
 * \date 2026-12-08
 * \warning to be replaced
 * \todo transfer repository to sql for robust search/filtering
*/
class FileCatalogStorage: public CatalogStorage {
  public:
    ///! \brief Save the catalog into the file
    void save(const MusicCatalog& catalog, const std::string& filename) const override;

    ///! \brief Load the catalog from the file
    void load(MusicCatalog& catalog, const std::string& filename) const override;
};

/*!
 * \file MusicCatalog.hpp
 * \brief Contains MusicCatalog class
*/

#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>

#include "CatalogItem.hpp"
#include "Track.hpp"
#include "Album.hpp"

/*!
 * \brief MusicCatalog class, owns all CatalogItems and manages them
 * \author apaww
 * \version 1.0.0
 * \date 2026-12-08
*/
class MusicCatalog {
  private:
    std::vector<CatalogItem*> items; ///< items owned by the catalog

    void copyItems(const MusicCatalog& other);

  public:
    ///! \brief Default constructor
    MusicCatalog();

    ///! \brief Copy constructor
    MusicCatalog(const MusicCatalog& other);

    ///! \brief Assignment operator
    MusicCatalog& operator=(const MusicCatalog& other);

    ///! \brief Destructor that deletes all items
    ~MusicCatalog();

    ///! \brief Adds CatalogItem
    void addItem(CatalogItem* item) { items.push_back(item); }

    ///! \brief Returns items
    const std::vector<CatalogItem*>& getItems() const { return items; }

    ///! \brief Removes the item by id
    bool removeItem(unsigned int item_id) {
      std::vector<CatalogItem*>::const_iterator it = std::find_if(items.begin(), items.end(), [item_id](CatalogItem* item) {
        return item->getItemId() == item_id;
      });

      if (it == items.end()) return false;

      delete *it;
      items.erase(it);

      return true;
    }

    ///! \brief Removes every item from the catalog
    void clear() {
      for (CatalogItem* item: items) delete item;
      items.clear();
    }

    ///! \brief Returns item with the given id or nullptr if not found
    CatalogItem* findItem(unsigned int item_id) const {
      for (CatalogItem* item: items) {
        if (item->getItemId() == item_id) return item;
      }
      return nullptr;
    }

    ///! \brief Returns all items of the artist
    std::vector<CatalogItem*> findByArtist(const std::string& artist) const {
      std::vector<CatalogItem*> result;
      std::copy_if(items.begin(), items.end(), std::back_inserter(result), [&artist](CatalogItem* item) {
        return item->getArtist().find(artist) != std::string::npos;
      });

      return result;
    }

    ///! \brief Returns all tracks and albums of the genre
    std::vector<CatalogItem*> findByGenre(const std::string& genre) const {
      std::vector<CatalogItem*> result;
      std::copy_if(items.begin(), items.end(), std::back_inserter(result), [&genre](CatalogItem* item) {
        const Track* track = dynamic_cast<const Track*>(item);

        if (track != nullptr) return track->getGenre().find(genre) != std::string::npos;

        const Album* album = dynamic_cast<const Album*>(item);

        if (album == nullptr) return false;

        for (size_t i = 0; i < album->getTrackCount(); ++i) {
          if (album->getTrack(i).getGenre().find(genre) != std::string::npos) return true;
        }

        return false;
      });

      return result;
    }

    ///! \brief Sort the items by title, then artist
    void sortByTitle() {
      std::sort(items.begin(), items.end(), [](CatalogItem* first, CatalogItem* second) {
        return *first < *second;
      });
    }

    ///! \brief Returns the total duration in seconds
    unsigned int getTotalDuration() const {
      unsigned int duration = 0;
      for (CatalogItem* item: items) duration += item->getDuration();

      return duration;
    }

    ///! \brief Return the number of items in the catalog
    size_t getSize() const { return items.size(); }

    ///! \brief Check if the catalog is empty
    bool isEmpty() const { return items.empty(); }

    ///! \brief Output every item into the ostream (STDOUT by default)
    void printAll(std::ostream& os = std::cout) const {
      for (CatalogItem* item: items) item->printItem(os);
    }

    friend std::ostream& operator<<(std::ostream& os, const MusicCatalog& catalog);
};

std::ostream& operator<<(std::ostream& os, const MusicCatalog& catalog);

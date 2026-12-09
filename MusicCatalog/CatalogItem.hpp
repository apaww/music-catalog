/*!
 * \file CatalogItem.hpp
 * \brief Contains abstract CatalogItem class
*/

#pragma once

#include <iostream>
#include <string>
#include <stdexcept>

/*!
 * \brief Abstract CatalogItem class
 * \author apaww
 * \version 1.0.0
 * \date 2026-12-08
*/
class CatalogItem {
  protected:
    static unsigned int last_id;

    const unsigned int item_id; ///< unique id
    std::string title; ///< title
    std::string artist; ///< artist
    unsigned int year; ///< release year

    void validate() const {
      if (title.empty()) throw std::invalid_argument("Title should not be empty!");
      if (artist.empty()) throw std::invalid_argument("Artist should not be empty!");
      if (year < 1300 || year > 2026) throw std::invalid_argument("Year should be between 1300 and 2026!");
    }

  public:
    ///! \brief Constructor with title, artist and year + validateing fields
    CatalogItem(const std::string& title, const std::string& artist, unsigned int year):
          item_id(++last_id), title(title), artist(artist), year(year) {
      validate();
    }

    ///! \brief Default destructor
    virtual ~CatalogItem() = default;

    ///! \brief Returns the unique id of the item
    unsigned int getItemId() const { return item_id; }

    ///! \brief Returns the title
    const std::string& getTitle() const { return title; }

    ///! \brief Returns the artist
    const std::string& getArtist() const { return artist; }

    ///! \brief Returns the release year
    unsigned int getYear() const { return year; }

    ///! \brief Outputs the item into ostream (STDOUT by default)
    virtual void printItem(std::ostream& os = std::cout) const = 0;

    ///! \brief Saves the item into ostream (items are stored as rows, like csv)
    virtual void saveItem(std::ostream& os) const = 0;

    ///! \brief Returns the type name (eg Track or Album)
    virtual std::string getType() const = 0;

    ///! \brief Returns duration in seconds
    virtual unsigned int getDuration() const = 0;

    ///! \brief Plays the item
    virtual void play() const = 0;

    ///! \brief Creates a copy of the item
    virtual CatalogItem* clone() const = 0;

    ///! \brief Compares items by title and then by artist
    bool operator<(const CatalogItem& other) const {
      if (title != other.title) return title < other.title;

      return artist < other.artist;
    }

    ///! \brief Compares items by unique identifier
    bool operator==(const CatalogItem& other) const {
      return item_id == other.item_id;
    }

    friend std::ostream& operator<<(std::ostream& os, const CatalogItem& item);
};

std::ostream& operator<<(std::ostream& os, const CatalogItem& item);

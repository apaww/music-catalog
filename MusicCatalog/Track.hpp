/*!
 * \file Track.hpp
 * \brief Contains Track child class
*/

#pragma once

#include "CatalogItem.hpp"

/*!
 * \brief Track implementation of CatalogItem
 * \author apaww
 * \version 1.0.0
 * \date 2026-12-08
*/
class Track: public CatalogItem {
  protected:
    std::string album; ///< album
    std::string genre; ///< genre
    unsigned int duration; ///< duration in seconds

  public:
    ///! \brief Constructor with all track fields
    Track(const std::string& title, const std::string& artist, unsigned int year, const std::string& album, const std::string& genre, unsigned int duration): CatalogItem(title, artist, year), album(album), genre(genre), duration(duration) {
      if (duration == 0) throw std::invalid_argument("Duration should be bigger than zero!");
    }

    ///! \brief Return the album
    const std::string& getAlbum() const { return album; }

    ///! \brief Return the genre
    const std::string& getGenre() const { return genre; }

    ///! \brief Return the duration in seconds
    unsigned int getDuration() const override { return duration; }

    ///! \brief Return the duration formatted as minutes and seconds
    std::string getFormattedDuration() const {
      unsigned int minutes = duration / 60;
      unsigned int seconds = duration % 60;

      return std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds);
    }

    ///! \brief Outputs the track into ostream (STDOUT by default)
    void printItem(std::ostream& os = std::cout) const override {
      os << "[" << getType() << "] " << item_id << " | " << title << " | " << artist << " | " << year << " | " << album << " | " << genre << " | " << getFormattedDuration() << std::endl;
    }

    ///! \brief Saves the track into the ostream
    void saveItem(std::ostream& os) const override {
      os << getType() << "|" << title << "|" << artist << "|" << year << "|" << album << "|" << genre << "|" << duration << std::endl;
    }

    ///! \brief Return type of CatalogItem (in this case it's "Track")
    std::string getType() const override { return "Track"; }

    ///! \brief Play the track
    void play() const override {
      std::cout << "Playing track \"" << title << "\" by " << artist << std::endl;
    }

    ///! \brief Create a copy of the track
    CatalogItem* clone() const override { return new Track(*this); }
};

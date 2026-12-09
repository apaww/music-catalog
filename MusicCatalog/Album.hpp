/*!
 * \file Album.hpp
 * \brief Contains Album(child of CatalogItem) class
*/

#pragma once

#include <vector>

#include "CatalogItem.hpp"
#include "Track.hpp"

/*!
 * \brief Album contains (owns) tracks
 * \author apaww
 * \version 1.0.0
 * \date 2026-12-08
*/
class Album: public CatalogItem {
  protected:
    std::vector<Track> tracks;

  public:
    ///! \brief Constructor with title, artist and year
    Album(const std::string& title, const std::string& artist, unsigned int year): CatalogItem(title, artist, year) {}

    ///! \brief Add a track to the album
    void addTrack(const Track& track) { tracks.push_back(track); }

    ///! \brief Return the number of tracks
    size_t getTrackCount() const { return tracks.size(); }

    ///! \brief Return the track by index
    const Track& getTrack(size_t index) const { return tracks.at(index); }

    ///! \brief Returns the total duration of the album in seconds
    unsigned int getDuration() const override {
      unsigned int duration = 0;

      for (const Track& track: tracks) {
        duration += track.getDuration();
      }

      return duration;
    }

    ///! \brief Outputs the album and its tracks into ostream(STDOUT is defautl)
    void printItem(std::ostream& os = std::cout) const override {
      unsigned int minutes = getDuration() / 60;
      unsigned int seconds = getDuration() % 60;

      os << "[" << getType() << "] " << item_id << " | " << title
        << " | " << artist << " | " << year << " | tracks: " << tracks.size()
        << " | " << minutes << ":" << (seconds < 10 ? "0" : "") << seconds << std::endl;

      for (const Track& track: tracks) {
        os << "    ";
        track.printItem(os);
      }
    }

    ///! \brief Return type of CatalogItem (in this case it's "Album")
    std::string getType() const override { return "Album"; }

    ///! \brief Save album and its tracks to ostream using '|' as splitter
    void saveItem(std::ostream& os) const override {
      os << getType() << "|" << title << "|" << artist << "|" << year << "|" << tracks.size() << std::endl;
      for (const Track& track: tracks) track.saveItem(os);
    }

    ///! \brief Plays the album
    void play() const override {
      std::cout << "Playing album \"" << title << "\" by " << artist << std::endl;
      for (const Track& track: tracks) track.play();
    }

    ///! \brief Creates a copy
    CatalogItem* clone() const override { return new Album(*this); }
};

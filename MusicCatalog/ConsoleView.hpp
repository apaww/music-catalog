/*!
 * \file ConsoleView.hpp
 * \brief Contains ConsoleView class
*/

#pragma once

#include <string>
#include <vector>

#include "CatalogStorage.hpp"
#include "MusicCatalog.hpp"

/*!
 * \brief ConsoleView class
 * \author apaww
 * \version 1.0.0
 * \date 2026-12-08
 * \todo migrate to non cannonical TUI (like vi or nano) with keybinds support
*/
class ConsoleView {
  private:
    MusicCatalog& catalog;
    const CatalogStorage& storage;

    unsigned int readNumber() const;
    std::string readText(const std::string& prompt) const;
    void printMenu() const;
    void printPressed(int command) const;
    void addTrack();
    void addAlbum();
    void showCatalog() const;
    void removeItem();
    void showItems(const std::vector<CatalogItem*>& items) const;
    void searchByArtist() const;
    void filterByGenre() const;
    void playItem() const;
    void saveCatalog() const;
    void loadCatalog() const;
    void handleCommand(int command);

  public:
    ///! \brief Constructor with music catalog and storage
    ConsoleView(MusicCatalog& catalog, const CatalogStorage& storage): catalog(catalog), storage(storage) {}

    ///! \brief Run menu loop
    void run();
};

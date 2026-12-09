#include "ConsoleView.hpp"
#include "FileCatalogStorage.hpp"
#include "MusicCatalog.hpp"

int main() {
	MusicCatalog catalog;
	FileCatalogStorage storage;
	ConsoleView view(catalog, storage);

	view.run();

	return 0;
}

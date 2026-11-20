#include "services/Ranker.h"

#include "core/MusicError.h"

Ranker::Ranker(Library &library, SongRepository &songs)
    : _library(library)
    , _songs(songs)
{
}

void Ranker::setRank(const Song &song, Rank rank)
{
    if (song.rank == rank)
    {
        return;
    }

    _library.move(song.name, song.rank, rank);
    try
    {
        _songs.updateRank(song.id, rank);
    }
    catch (const MusicError &error)
    {
        try
        {
            _library.move(song.name, rank, song.rank);
        }
        catch (const MusicError &undoError)
        {
            throw MusicError(std::string(error.what()) + "; and the file could not be moved back ("
                + undoError.what() + "), run 'music-cli organize'");
        }
        throw;
    }
}

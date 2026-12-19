#include "MapRendererBaseResourcesCollection.h"

OsmAnd::MapRendererBaseResourcesCollection::MapRendererBaseResourcesCollection(const MapRendererResourceType type_)
    : _snapshotLockFailures(0)
    , type(type_)
{
}

OsmAnd::MapRendererBaseResourcesCollection::~MapRendererBaseResourcesCollection()
{
}

void OsmAnd::MapRendererBaseResourcesCollection::recordSnapshotLockFailure() const
{
    _snapshotLockFailures.fetchAndAddOrdered(1);
}

void OsmAnd::MapRendererBaseResourcesCollection::resetSnapshotLockFailures() const
{
    _snapshotLockFailures.fetchAndStoreOrdered(0);
}

int OsmAnd::MapRendererBaseResourcesCollection::getSnapshotLockFailureCount() const
{
    return _snapshotLockFailures.loadAcquire();
}

OsmAnd::MapRendererResourceType OsmAnd::MapRendererBaseResourcesCollection::getType() const
{
    return type;
}

#include "MapRendererBaseResourcesCollection.h"

OsmAnd::MapRendererBaseResourcesCollection::MapRendererBaseResourcesCollection(const MapRendererResourceType type_)
    : _snapshotLockFailures(0)
    , _snapshotUpdateCalls(0)
    , _snapshotUpdateSuccesses(0)
    , _snapshotUpdateNoops(0)
    , type(type_)
{
}

OsmAnd::MapRendererBaseResourcesCollection::~MapRendererBaseResourcesCollection()
{
}

void OsmAnd::MapRendererBaseResourcesCollection::recordSnapshotUpdateCall() const
{
    _snapshotUpdateCalls.fetchAndAddOrdered(1);
}

void OsmAnd::MapRendererBaseResourcesCollection::recordSnapshotUpdateSuccess() const
{
    _snapshotUpdateSuccesses.fetchAndAddOrdered(1);
}

void OsmAnd::MapRendererBaseResourcesCollection::recordSnapshotUpdateNoop() const
{
    _snapshotUpdateNoops.fetchAndAddOrdered(1);
}

int OsmAnd::MapRendererBaseResourcesCollection::getSnapshotUpdateCallCount() const
{
    return _snapshotUpdateCalls.loadAcquire();
}

int OsmAnd::MapRendererBaseResourcesCollection::getSnapshotUpdateSuccessCount() const
{
    return _snapshotUpdateSuccesses.loadAcquire();
}

int OsmAnd::MapRendererBaseResourcesCollection::getSnapshotUpdateNoopCount() const
{
    return _snapshotUpdateNoops.loadAcquire();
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

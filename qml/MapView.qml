import QtQuick 2.1
import QtQuick.Window 2.1
import QtLocation 5.6
import QtPositioning 5.6
import QtQuick.Controls 1.4

Rectangle
{
    id: mapView
    objectName: "mapView"
    visible: true

    Plugin {
        id: mapPlugin
        name: "osm"
        PluginParameter { name: "osm.useragent"; value: "My great Qt OSM application" }
        PluginParameter { name: "osm.mapping.host"; value: "http://osm.tile.server.address/" }
        PluginParameter { name: "osm.mapping.copyright"; value: "All mine" }
        PluginParameter { name: "osm.routing.host"; value: "http://osrm.server.address/viaroute" }
        PluginParameter { name: "osm.geocoding.host"; value: "http://geocoding.server.address" }
        PluginParameter {
            name: "osm.mapping.providersrepository.disabled"
            value: true
        }
    }

    Map
    {
        id: map
        anchors.fill: parent
        plugin: mapPlugin
        zoomLevel: (maximumZoomLevel - minimumZoomLevel)/2
        center: QtPositioning.coordinate(39.925533, 32.866287) // Ankara

        MapQuickItem
        {
            id:marker
            sourceItem: Image{
                id: image
                source: "qrc:/icons/plane.png"

            }
            coordinate: map.center
            anchorPoint.x: image.width / 2
            anchorPoint.y: image.height / 2
        }
    }

    GroupBox{
        title:"Map Types"
        ComboBox{
            model:map.supportedMapTypes
            textRole:"description"
            onCurrentIndexChanged: map.activeMapType = map.supportedMapTypes[currentIndex]
        }
    }

    function setrotation(angle)
    {
        map.bearing = angle;
        map.update();
    }

    function recenter(lat,lng)
    {
        map.clearMapItems();
        marker.coordinate.latitude = lat;
        marker.coordinate.longitude = lng;
        map.addMapItem(marker);
        map.center.latitude = lat;
        map.center.longitude = lng;
        map.update();
    }

}

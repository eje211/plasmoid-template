pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Effects
import QtGraphs

import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.components as PlasmaComponents
import org.kde.kirigami as Kirigami

import org.kde.plasma.dexcommonitor 1.0


GridLayout {
    id: main
    objectName: "MonitorFullInterface"
    height: 10 * Kirigami.Units.gridUnit
    width: 15 * Kirigami.Units.gridUnit

    property int reading: -1
    property string error: ""
    property string trend: ""
    property int unit: 0
    property list<GlucoseReading> graphData: []
    readonly property int expectedTimeGap: 5 * 60 * 1000 // Five minutes in milliseconds
    readonly property int markerRadius: 3
    readonly property real graphPadding: .5
    readonly property real upperTargetRange: 180
    readonly property real lowerTargetRange: 70
    readonly property list<string> units: ["mg/dl", "mmol/l"]
    // mg/dl / 18 = mmol/l.
    // For example, 90mg/dl = (90 / 18) mmol/l = 5.0 mmol/l
    readonly property int ml2mmolRatio: 18

    function hasLoaded() {
        return reading !== -1
    }
    function resetBound(target, Xvalue): void {
        target.clear()
        target.append(0, Xvalue)
        target.append(maxX(), Xvalue)
    }

    function maxX() {
        return main.graphData.length === 0 ? 0 : main.graphData.length - 1
    }

    function localReading(reading) {
        let ratio = 0
        switch (unitSelected) {
            case 0: // mg/dl
                ratio = 1
                break
            case 1: // mmol/l
                ratio = mgdl2mmolRatio
                break
            default:
                ratio = 1
        }
        return reading * ratio
    }

    function resetAreaSeries() {
        resetBound(targetRange.upperSeries, upperTargetRange)
        resetBound(targetRange.lowerSeries, lowerTargetRange)
        upperBound.clear()
        upperBound.append(-graphPadding, upperTargetRange)
        upperBound.append(maxX() + graphPadding, upperTargetRange)
        lowerBound.clear()
        lowerBound.append(-graphPadding, lowerTargetRange)
        lowerBound.append(maxX() + graphPadding, lowerTargetRange)
    }

    function hasError() {
        return error.length > 1
    }

    onTrendChanged: function() {
        arrowIcon.source = Qt.resolvedUrl(`../images/arrows/${main.trend}.svg`)
    }

    onGraphDataChanged: function() {
        let lastTime = 0
        let shifter = 0
        scatterSeries.clear()
        for (let i = main.graphData.length - 1; i - shifter >= 0; i--) {
            // Skip over missing values.
            if (lastTime !== 0) {
                let newTime = main.graphData[i].timestamp.getTime()
                let timeGaps = Math.round((lastTime - newTime) / expectedTimeGap)
                i -= timeGaps - 1
                shifter += timeGaps - 1
                lastTime = newTime
            }
            scatterSeries.append(i, main.graphData[i].value)
            lastTime = main.graphData[i].timestamp.getTime()
        }
        let graphLReading = main.graphData[main.graphData.length - 1]
        reading = graphLReading.value
        resetAreaSeries()
    }

    ColumnLayout {
        id: interfaceContainer
        Layout.leftMargin: 0.1 * Kirigami.Units.gridUnit
        Layout.rightMargin: 1.5 * Kirigami.Units.gridUnit
        Layout.topMargin: 1 * Kirigami.Units.gridUnit
        Layout.bottomMargin: 0.1 * Kirigami.Units.gridUnit
        RowLayout {
            Layout.leftMargin: 2 * Kirigami.Units.gridUnit
            Layout.bottomMargin: -0.5 * Kirigami.Units.gridUnit
            ColumnLayout {
                id: glucose
                visible: main.reading !== 0
                Label {
                    font.pixelSize: 45
                    text: hasLoaded() ? (hasError() ? "Error" :
                        main.reading) : ""
                }
            }
            ColumnLayout {
                Label {
                    visible: hasLoaded()
                    font.pixelSize: 30
                    text: main.units[main.unitSelected]
                }
            }
            ColumnLayout {
                id: trendContainer
                Layout.leftMargin: 2 * Kirigami.Units.gridUnit
                Image {
                    id: arrowIcon
                    layer.enabled: true
                    source: Qt.resolvedUrl("../images/Transparent.svg")

                    fillMode: Image.PreserveAspectFit
                    sourceSize.height: Kirigami.Units.gridUnit * 3
                    sourceSize.width: Kirigami.Units.gridUnit * 3
                    layer.effect: MultiEffect {
                        colorization: 1.0
                        colorizationColor: Kirigami.Theme.textColor
                        brightness: 1.0
                    }
                }
            }
        }
        RowLayout {
            Layout.minimumHeight: Kirigami.Units.gridUnit * 6
            ColumnLayout {
                Layout.minimumHeight: Kirigami.Units.gridUnit * 6
                GraphsView {
                    theme: GraphsTheme {
                        grid.mainColor: Qt.rgba(
                            Kirigami.Theme.disabledTextColor.r,
                            Kirigami.Theme.disabledTextColor.g,
                            Kirigami.Theme.disabledTextColor.b,
                            0.3)
                        backgroundVisible: false
                    }

                    AreaSeries {
                        id: targetRange
                        upperSeries: LineSeries {
                            id: upperBound
                        }
                        lowerSeries: LineSeries {
                            id: lowerBound
                        }
                        color: Qt.rgba(
                            Kirigami.Theme.positiveTextColor.r,
                            Kirigami.Theme.positiveTextColor.g,
                            Kirigami.Theme.positiveTextColor.b,
                            0.2)
                        borderColor: "transparent"
                        borderWidth: 0
                    }

                    axisX: ValueAxis {
                        max: maxX() + graphPadding
                        min: graphPadding
                        tickAnchor: 0
                        tickInterval: 4
                        labelDelegate: Label {
                            color: Kirigami.Theme.disabledTextColor
                            font.pixelSize: 10
                        }
                    }
                    axisY: ValueAxis {
                        max: 300
                        tickInterval: 50
                        labelDelegate: Label {
                            color: Kirigami.Theme.disabledTextColor
                            font.pixelSize: 10
                        }
                    }

                    ScatterSeries {
                        id: scatterSeries
                        name: "Glucose"
                        color: Kirigami.Theme.highlightColor
                        pointDelegate: Rectangle {
                            width: markerRadius * 2
                            height: markerRadius * 2
                            radius: markerRadius
                            color: Kirigami.Theme.highlightColor
                        }
                    }

                    Layout.fillHeight: true
                    Layout.fillWidth: true
                }
            }
        }
    }
}
// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtWebEngine
import views

ApplicationWindow {
    id: window
    width: 1020
    height: 680
    minimumWidth: 200
    minimumHeight: 250
    visible: true
    title: qsTr("DiceUi")


    component CusHandle: Rectangle {
        id: handleDelegate

        property bool pressed //SplitHandle.pressed
        property bool hovered //SplitHandle.hovered
        property real pHeight

        property bool vertical: false

        implicitWidth: 4
        implicitHeight: 4
        color: handleDelegate.pressed ? "#black"
                                      : (handleDelegate.hovered? Qt.lighter("#888888", 1.1) : "#888888")

        containmentMask: Item {
            x: handleDelegate.vertical ? 0 : (handleDelegate.width - width) / 2
            y: handleDelegate.vertical ? (handleDelegate.height - height) / 2 : 0
            width: handleDelegate.vertical ? handleDelegate.pHeight : 64
            height:handleDelegate.vertical ?  64 : handleDelegate.pHeight
        }
    }


    ColumnLayout {
        anchors.fill: parent

        RowLayout {
            Layout.fillWidth: true
            Label {
                text: qsTr("Command:")
            }
            TextField {
                id: command
                text: "2C\"card1\"Z\"card1\""
                Layout.fillWidth: true
                onEditingFinished: DiceParserController.roll(command.text)
            }
            Button {
                text: qsTr("Roll")
                onClicked: DiceParserController.roll(command.text)
            }
        }

        SplitView {
            id: splitView1
            Layout.fillHeight: true
            Layout.fillWidth: true
            handle: CusHandle {
                pressed: SplitHandle.pressed
                hovered: SplitHandle.hovered
                pHeight: splitView1.height
            }
            ListView {
                id: list
                SplitView.fillHeight: true
                SplitView.preferredWidth: 300
                model: DiceParserController.resultModel
                delegate: ItemDelegate {
                    id: delegate
                    required property string result
                    text: result

                    width: list.width
                    height: 40

                    onClicked: console.log("clicked:", result)

                    contentItem: Label {
                        text: delegate.result
                        textFormat: Text.StyledText
                        verticalAlignment: Qt.AlignVCenter
                        horizontalAlignment: Qt.AlignHCenter
                        height: delegate.height
                    }

                    background: Rectangle {
                        radius: 8

                        border.width: 1
                        border.color: "black"
                    }
                }
            }
            SplitView {
                id: splitView2
                SplitView.fillHeight: true
                SplitView.fillWidth: true
                //orientation: Qt.Vertical

                handle: CusHandle {
                    pressed: SplitHandle.pressed
                    hovered: SplitHandle.hovered
                    pHeight: splitView2.height
                }

                SplitView {
                    id: splitView3
                    orientation: Qt.Vertical

                    SplitView.fillWidth: true
                    SplitView.fillHeight: true
                    handle: CusHandle {
                        pressed: SplitHandle.pressed
                        hovered: SplitHandle.hovered
                        pHeight: splitView3.width
                        vertical: true
                    }
                    ScrollView {
                        SplitView.fillWidth: true
                        TextArea {
                            text: DiceParserController.objectTree
                        }
                    }
                    ScrollView {
                        SplitView.fillWidth: true
                        SplitView.fillHeight: true
                        DiceImageViewer {
                            id: imageView
                            //anchors.centerIn: parent
                            anchors.fill: parent
                            imageData: DiceParserController.imageData

                            // The wheel zooms in and out around the cursor position.
                            WheelHandler {
                                onWheel: (event) => {
                                    const previousZoom= imageView.zoom
                                    const cursor= Qt.point(event.x - imageView.width / 2,
                                                           event.y - imageView.height / 2)
                                    imageView.zoom= previousZoom * Math.pow(1.0015, event.angleDelta.y)
                                    const appliedZoom= imageView.zoom / previousZoom
                                    if(Math.abs(appliedZoom - 1) > 0.000001) {
                                        // Keep the point under the cursor fixed while zooming.
                                        imageView.offset= Qt.point(cursor.x * (1 - appliedZoom) + imageView.offset.x * appliedZoom,
                                                                   cursor.y * (1 - appliedZoom) + imageView.offset.y * appliedZoom)
                                        event.accepted= true
                                    }
                                }
                            }

                            // Drag pans the image; a double click resets the view.
                            MouseArea {
                                anchors.fill: parent
                                acceptedButtons: Qt.LeftButton
                                property point pressPosition
                                property point pressOffset
                                onPressed: (mouse) => {
                                    pressPosition= Qt.point(mouse.x, mouse.y)
                                    pressOffset= imageView.offset
                                }
                                onPositionChanged: (mouse) => {
                                    if(pressed)
                                        imageView.offset= Qt.point(pressOffset.x + mouse.x - pressPosition.x,
                                                                   pressOffset.y + mouse.y - pressPosition.y)
                                }
                                onDoubleClicked: {
                                    imageView.zoom= 1
                                    imageView.offset= Qt.point(0, 0)
                                }
                            }
                        }
                    }
                }


                    ColumnLayout {
                        SplitView.fillWidth: true
                        SplitView.fillHeight: true
                        TabBar {
                            id: tabBar
                            Layout.fillWidth: true
                            currentIndex: 0
                            TabButton {
                                text: qsTr("Result")
                            }
                            TabButton {
                                text: qsTr("Alias")
                            }
                            TabButton {
                                text: qsTr("Card")
                            }
                        }
                        StackLayout {
                            currentIndex: tabBar.currentIndex
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            TextArea {
                                text: DiceParserController.result
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                            }
                            AliasEdit {
                                Layout.fillWidth: true
                                Layout.fillHeight: true
                            }
                            ScrollView {
                                TextArea {
                                    text: DiceParserController.deckData
                                    Layout.fillWidth: true
                                    Layout.fillHeight: true
                                }
                            }
                        }
                    }

            }
        }
    }
}
//ui->m_treeedit->setPlainText(dot);
//ui->m_webview->setUrl(QString("https://dreampuf.github.io/GraphvizOnline/?engine=dot#%1").arg(dot));
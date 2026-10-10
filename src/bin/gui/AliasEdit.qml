import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import views

Pane {
    id: root
    RowLayout {
        anchors.fill: parent
        ListView {
            Layout.fillHeight: true
            Layout.fillWidth: true
            model: DiceParserController.aliases
            delegateModelAccess: DelegateModel.ReadWrite
            delegate: RowLayout {
                id: delegate
                required property string pattern
                required property string command
                required property string comment
                required property bool disabled
                required property bool method
                width: ListView.width

                opacity: disabled ? 0.5 : 1.

                TextField {
                    text:pattern
                    onEditingFinished: {
                        console.log("Edit pattern",text)
                        pattern = text
                    }
                }
                TextField {
                    text:command
                    onEditingFinished: {
                        delegate.command = text
                    }
                }
                Switch {
                    id: methodSw
                    checked: delegate.method
                    onClicked: {
                        delegate.method = !methodSw.checked
                    }
                }
                Switch {
                    id: disabledSw
                    checked: delegate.disabled
                    onClicked: {
                        delegate.disabled = !disabledSw.checked
                    }
                }
                TextField {
                    text:comment
                    onEditingFinished: {
                        delegate.comment = text
                    }
                }
            }
        }
        ColumnLayout {
            Button {
                icon.name: "add"
                icon.color: "transparent"
                onClicked: {
                    DiceParserController.aliases.appendAlias("pattern","cmd")
                }
            }
            Button {
                icon.name: "document-save"
                icon.color: "transparent"
                onClicked: {
                    DiceParserController.aliases.writeSettings()
                }
            }
        }
    }
}
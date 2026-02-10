import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Window {
    id: root
    width: 400
    height: 650
    visible: true
    title: qsTr("Máy Tính")
    color: "#f0f0f0"
    
    // Không cho phép resize
    minimumWidth: 400
    maximumWidth: 400
    minimumHeight: 650
    maximumHeight: 650

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 0
        spacing: 0

        // Menu - bar
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 40
            color: "#ffffff"
            
            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: 10
                
                Button {
                    text: "☰"
                    flat: true
                    font.pixelSize: 16
                    onClicked: menuPopup.open()
                    
                    Menu {
                        id: menuPopup
                        y: parent.height
                        
                        MenuItem {
                            text: "Lịch sử"
                            onTriggered: historyDialog.open()
                        }
                        
                        MenuItem {
                            text: "Xóa lịch sử"
                            onTriggered: {
                                database.clearHistory()
                            }
                        }
                    }
                }
                
                Label {
                    text: "Standard"
                    font.pixelSize: 14
                    Layout.fillWidth: true
                }
            }
        }

        // Display area
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 150
            color: "#f0f0f0"
            
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 5

                // Expression display
                Label {
                    id: expressionLabel
                    Layout.fillWidth: true
                    Layout.preferredHeight: 40
                    text: calculator.expression
                    font.pixelSize: 16
                    color: "#666666"
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignBottom
                    elide: Text.ElideLeft
                }

                // Result display
                Label {
                    id: displayLabel
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    text: calculator.display
                    font.pixelSize: 48
                    font.bold: true
                    horizontalAlignment: Text.AlignRight
                    verticalAlignment: Text.AlignBottom
                    elide: Text.ElideRight
                }
            }
        }

        // Buttons area
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#f0f0f0"
            
            GridLayout {
                anchors.fill: parent
                anchors.margins: 10
                rows: 6
                columns: 4
                rowSpacing: 5
                columnSpacing: 5

                // Row 1: %, CE, C, ⌫
                CalcButton {
                    text: "%"
                    onClicked: calculator.percentage()
                }
                CalcButton {
                    text: "CE"
                    onClicked: calculator.clearEntry()
                }
                CalcButton {
                    text: "C"
                    onClicked: calculator.clear()
                }
                CalcButton {
                    text: "⌫"
                    onClicked: calculator.backspace()
                }

                // Row 2: 1/x, x², √, ÷
                CalcButton {
                    text: "1/x"
                    enabled: false
                }
                CalcButton {
                    text: "x²"
                    enabled: false
                }
                CalcButton {
                    text: "√"
                    enabled: false
                }
                CalcButton {
                    text: "÷"
                    isOperator: true
                    onClicked: calculator.appendOperator("÷")
                }

                // Row 3: 7, 8, 9, ×
                CalcButton {
                    text: "7"
                    onClicked: calculator.appendNumber("7")
                }
                CalcButton {
                    text: "8"
                    onClicked: calculator.appendNumber("8")
                }
                CalcButton {
                    text: "9"
                    onClicked: calculator.appendNumber("9")
                }
                CalcButton {
                    text: "×"
                    isOperator: true
                    onClicked: calculator.appendOperator("×")
                }

                // Row 4: 4, 5, 6, -
                CalcButton {
                    text: "4"
                    onClicked: calculator.appendNumber("4")
                }
                CalcButton {
                    text: "5"
                    onClicked: calculator.appendNumber("5")
                }
                CalcButton {
                    text: "6"
                    onClicked: calculator.appendNumber("6")
                }
                CalcButton {
                    text: "-"
                    isOperator: true
                    onClicked: calculator.appendOperator("-")
                }

                // Row 5: 1, 2, 3, +
                CalcButton {
                    text: "1"
                    onClicked: calculator.appendNumber("1")
                }
                CalcButton {
                    text: "2"
                    onClicked: calculator.appendNumber("2")
                }
                CalcButton {
                    text: "3"
                    onClicked: calculator.appendNumber("3")
                }
                CalcButton {
                    text: "+"
                    isOperator: true
                    onClicked: calculator.appendOperator("+")
                }

                // Row 6: +/-, 0, ., =
                CalcButton {
                    text: "+/-"
                    onClicked: calculator.negate()
                }
                CalcButton {
                    text: "0"
                    onClicked: calculator.appendNumber("0")
                }
                CalcButton {
                    text: "."
                    onClicked: calculator.appendNumber(".")
                }
                CalcButton {
                    text: "="
                    isEquals: true
                    onClicked: calculator.calculate()
                }
            }
        }
    }

    // History Dialog
    Dialog {
        id: historyDialog
        title: "Lịch sử tính toán"
        width: 350
        height: 450
        x: (parent.width - width) / 2
        y: (parent.height - height) / 2
        modal: true
        
        ColumnLayout {
            anchors.fill: parent
            spacing: 10
            
            ListView {
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                
                model: ListModel {
                    id: historyModel
                }
                
                delegate: Rectangle {
                    width: ListView.view.width
                    height: 60
                    color: index % 2 === 0 ? "#f9f9f9" : "#ffffff"
                    border.color: "#e0e0e0"
                    border.width: 1
                    
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 8
                        spacing: 2
                        
                        Label {
                            text: model.expression
                            font.pixelSize: 14
                            color: "#666666"
                        }
                        
                        Label {
                            text: "= " + model.result
                            font.pixelSize: 16
                            font.bold: true
                        }
                    }
                    
                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            calculator.display = model.result
                            historyDialog.close()
                        }
                    }
                }
                
                ScrollBar.vertical: ScrollBar {}
            }
            
            Button {
                text: "Đóng"
                Layout.alignment: Qt.AlignRight
                onClicked: historyDialog.close()
            }
        }
        
        onOpened: {
            historyModel.clear()
            var history = database.getHistory()
            for (var i = 0; i < history.length; i++) {
                historyModel.append(history[i])
            }
        }
    }
}

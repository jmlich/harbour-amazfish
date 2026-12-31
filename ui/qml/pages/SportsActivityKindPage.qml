import "../components/"
import "../components/platform"
import "../components/Translation.js" as T
import "../components/ActivityIcons.js" as I
import "../components/ActivityKindGroups.js" as G
import QtQuick 2.0
import QtQuick.Layouts 1.1
import uk.co.piggz.amazfish 1.0

DialogListPL {
    id: dialog
    property string kindstring
    property int openGroup: -1 // index in G.activityKindGroups, -1 when all groups are closed

    title: qsTr("Select activity type")

    model: ListModel {
        id: actionKindModel;
    }



    delegate: ListItemPL {
        contentHeight: styler.themeItemSizeSmall + (styler.themePaddingMedium * 2)
        width: dialog.width
        emphasized: !isGroup && kindstring === dialog.kindstring
        Loader {
            id: workoutImage

            anchors.margins: styler.themePaddingMedium
            anchors.top: parent.top
            anchors.left: parent.left
            width: styler.themeItemSizeSmall
            height: width

            sourceComponent: IconPL {
                anchors.margins: styler.themePaddingMedium
                iconName: isGroup ? styler.iconDown : ""
                iconSource: isGroup ? "" : styler.activityIconPrefix + "icon-m-" + I.activityIcon(kindstring) + styler.customIconSuffix
                width: styler.themeItemSizeSmall
                height: width
                rotation: isGroup && groupIndex !== dialog.openGroup ? -90 : 0
            }

        }
        LabelPL {
            height: styler.themeItemSizeSmall

            anchors.margins: styler.themePaddingMedium
            anchors.left: workoutImage.right
            anchors.right: parent.right
            verticalAlignment: Text.AlignVCenter
            font.bold: isGroup
            text: name
        }

        onClicked: {
            if (!isGroup) {
                dialog.kindstring = kindstring
            } else {
                dialog.openGroup = dialog.openGroup === groupIndex ? -1 : groupIndex
                dialog.fillModel()
            }
        }

    }

    // One row per group; only the open group shows its kinds
    function fillModel() {
        actionKindModel.clear();
        for (var g = 0; g < G.activityKindGroups.length; g++) {
            var group = G.activityKindGroups[g];
            actionKindModel.append({ "isGroup": true, "groupIndex": g, "kindstring": "", "name": group.name });
            if (g !== openGroup) {
                continue;
            }
            for (var k = 0; k < group.kinds.length; k++) {
                actionKindModel.append({ "isGroup": false, "groupIndex": g, "kindstring": group.kinds[k],
                                         "name": T.translateSportKind(group.kinds[k]) });
            }
        }
    }

    Component.onCompleted: {
        for (var g = 0; g < G.activityKindGroups.length; g++) {
            if (G.activityKindGroups[g].kinds.indexOf(kindstring) >= 0) {
                openGroup = g;
            }
        }
        fillModel();
    }
}

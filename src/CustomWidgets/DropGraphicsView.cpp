#include "DropGraphicsView.h"
#include <QtNodes/internal/DataFlowGraphicsScene.h>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QKeyEvent>
#include <QMimeData>
#include <QCursor>
#include <QtNodes/internal/UndoCommands.h>

DropGraphicsView::DropGraphicsView(QWidget* parent) : QtNodes::GraphicsView(parent) {
    setAcceptDrops(true);
    setFocusPolicy(Qt::StrongFocus);
}

void DropGraphicsView::setMapGroupNames(const QMap<QString, QStringList>& mapGroupNames) {
    m_mapGroupNames = mapGroupNames;
}

bool DropGraphicsView::isNameContained(const QString& name) const {
    for (auto it = m_mapGroupNames.begin(); it != m_mapGroupNames.end(); ++it) {
        if (it.value().contains(name)) {
            return true;
        }
    }
    return false;
}

DropGraphicsView::~DropGraphicsView() {
}

void DropGraphicsView::placeNodeInScene(const QString& name, const QPoint& mousePos) {
    const auto scenePos = mapToScene(mousePos);
    m_Nodesscene->undoStack().push(new QtNodes::CreateCommand(m_Nodesscene, name, scenePos));
}

void DropGraphicsView::keyPressEvent(QKeyEvent* event) {
    if (!event) {
        QtNodes::GraphicsView::keyPressEvent(event);
        return;
    }

    if (event->key() == Qt::Key_Delete) {
        onDeleteSelectedObjects();
        event->accept();
        return;
    }

    const bool ctrl = event->modifiers().testFlag(Qt::ControlModifier);
    if (event->key() == Qt::Key_Escape) {
        if (scene()) {
            scene()->clearSelection();
        }
        event->accept();
        return;
    }
    if (ctrl && event->key() == Qt::Key_C) {
        onCopySelectedObjects();
        event->accept();
        return;
    }
    if (ctrl && event->key() == Qt::Key_V) {
        onPasteObjects();
        event->accept();
        return;
    }
    if (ctrl && event->key() == Qt::Key_D) {
        onDuplicateSelectedObjects();
        event->accept();
        return;
    }
    if (ctrl && event->key() == Qt::Key_Z) {
        if (m_Nodesscene && m_Nodesscene->undoStack().canUndo()) {
            m_Nodesscene->undoStack().undo();
        }
        event->accept();
        return;
    }
    if (ctrl && event->key() == Qt::Key_Y) {
        if (m_Nodesscene && m_Nodesscene->undoStack().canRedo()) {
            m_Nodesscene->undoStack().redo();
        }
        event->accept();
        return;
    }
    if (ctrl && (event->key() == Qt::Key_Plus || event->key() == Qt::Key_Equal)) {
        scaleUp();
        event->accept();
        return;
    }
    if (ctrl && event->key() == Qt::Key_Minus) {
        scaleDown();
        event->accept();
        return;
    }

    QtNodes::GraphicsView::keyPressEvent(event);
}

void DropGraphicsView::dragEnterEvent(QDragEnterEvent* event) {
    if (event->mimeData()->hasText()) {
        const QString droppedText = event->mimeData()->text();
        if (isNameContained(droppedText)) {
            event->accept();
        } else {
            event->ignore();
        }
    } else {
        event->ignore();
    }
}

void DropGraphicsView::dropEvent(QDropEvent* event) {
    if (event->mimeData()->hasText()) {
        // check if the name is contained in the map
        const QString droppedText = event->mimeData()->text();
        if (isNameContained(droppedText)) {
            placeNodeInScene(droppedText, event->position().toPoint());
            event->acceptProposedAction();
        } else {
            event->ignore();
        }
    } else {
        event->ignore();
    }
}

void DropGraphicsView::dragMoveEvent(QDragMoveEvent* event) {
    if (event->mimeData()->hasText()) { // Or any other condition you want to check
        event->acceptProposedAction();
    } else {
        event->ignore();
    }
}

void DropGraphicsView::dragLeaveEvent(QDragLeaveEvent* event) {
    event->accept();
}

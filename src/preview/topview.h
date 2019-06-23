// This file is part of Kame Editor.
// Copyright (C) 2019 beelzy
// 
// Kame Editor is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// Kame Editor is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
// 
// You should have received a copy of the GNU General Public License
// along with Kame Editor.  If not, see <https://www.gnu.org/licenses/>.

#ifndef TOPVIEW_H
#define TOPVIEW_H

#include <QOpenGLWidget>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include <QOpenGLTexture>
#include <QPropertyAnimation>

class TopView : public QOpenGLWidget {
    Q_OBJECT
    Q_PROPERTY(float scrollpos READ scrollpos WRITE setScrollPos);

    static const GLfloat TILE_X;
    static const GLfloat TILE_Y;

    static const GLfloat TEXTURE_X;
    static const GLfloat TEXTURE_Y;

    static const QColor DEFAULT_COLOR;
    static const QColor DEFAULT_TEXTMAIN_COLOR;
    static const QColor DEFAULT_MAIN_COLOR;
    static const QColor DEFAULT_SHADOW_COLOR;

    static const QColor DEFAULT_DEMO_MAIN_COLOR;
    static const QColor DEFAULT_DEMO_TEXTMAIN_COLOR;

    public:
        TopView(QWidget *parent = 0);
        ~TopView();
        QSize sizeHint() const;

        static const int DEMO_OFFSET = 10;
        static const QString DEFAULT_TEXTURE;

        enum class DrawType {
            NONE,
            COLOR,
            COLORTEXTURE,
            TEXTURE
        };

        enum class FrameType {
            SINGLE,
            FASTSCROLL,
            SLOWSCROLL
        };

        void setDrawType();
        void setTexture(QString path);
        void setTextureExt(QString path);
        void setAlpha(float value);
        void setGradientAlpha(float value);
        void setGradientBrightness(float value);
        void setAlphaExt(float value);

        void setFrameType();

        float scrollpos();
        void setScrollPos(float value);

    public slots:
        void onIconChange(QWidget *icon);
        void onScrollPositionChange(int pos);
        void onPageScroll(QPointF start, QPointF end);
        void enableScrolling();
        void setColor(QColor color);

        void setMainColor(QColor value);
        void setShadowColor(QColor value);
        void setTextMainColor(QColor value);
        void updateColors(bool defaultValue);

        void setDemoMainColor(QColor value);
        void setDemoTextMainColor(QColor value);
        void updateDemoColors(bool defaultValue);

        void setAnimated(bool value);

    protected:
        void initializeGL();
        void resizeGL(int width, int height);
        void paintGL();
        void cleanup();
        void drawForeground(QPainter *p);
        void updateDrawType();
        void checkUpdate();
        bool needsUpdate();

    private:
        void drawButtons(QPainter *p);
        void drawStatus(QPainter *p);
        void drawText(QPainter *p);
        QMatrix4x4 _pMatrix;
        QOpenGLShaderProgram *_tileshader;
        QOpenGLShaderProgram *_textureshader;
        QOpenGLVertexArrayObject _vao;
        QOpenGLBuffer _vbo;
        QOpenGLBuffer _tvbo;
        QOpenGLTexture *_texture;
        QOpenGLTexture *_textureext;
        QImage *_battery;
        QImage _textureimage;
        QImage _textureextimage;
        QString _texturepath;
        QString _textureextpath;
        QVector<GLfloat> _vertices;
        QVector<QVector2D> _uv;
        QColor _color;
        QColor _textcolor;
        QColor _main;
        QColor _shadow;
        QColor _demomain;
        QColor _demotextmain;
        QTimer *_timer;
        QTimer *_demotimer;
        int _colorid;
        int _timeid;
        int _texturetimeid;
        QString _text;
        bool _scrollenabled;
        GLfloat _scrollpos;
        GLfloat _gradientbrightness;
        GLfloat _gradientalpha;
        GLfloat _alpha;
        GLfloat _alphaext;
        QPropertyAnimation *_scrollanimation;
        int _demoscrollpos;
        bool _animated;
        bool _timeractivated;

        DrawType _drawtype;
};

#endif // TOPVIEW_H

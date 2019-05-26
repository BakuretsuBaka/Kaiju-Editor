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

    static const QString DEFAULT_TEXTURE;

    public:
        TopView(QWidget *parent = 0);
        ~TopView();
        QSize sizeHint() const;

        static const int DEMO_OFFSET = 10;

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

        void setDrawType(DrawType type);
        void setTexture(QString path);

        void setFrameType(FrameType type);
        FrameType frametype();

        float scrollpos();
        void setScrollPos(float value);

    public slots:
        void onIconChange(QWidget *icon);
        void onScrollPositionChange(int pos);
        void onPageScroll(QPointF start, QPointF end);
        void enableScrolling();

    protected:
        void initializeGL();
        void resizeGL(int width, int height);
        void paintGL();
        void cleanup();
        void drawForeground(QPainter *p);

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
        QTimer *_timer;
        QTimer *_demotimer;
        int _colorid;
        int _timeid;
        int _texturetimeid;
        QString _text;
        bool _scrollenabled;
        GLfloat _scrollpos;
        QPropertyAnimation *_scrollanimation;
        int _demoscrollpos;
        DrawType _drawtype;
        FrameType _frametype;
};

#endif // TOPVIEW_H

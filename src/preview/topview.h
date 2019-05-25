#ifndef TOPVIEW_H
#define TOPVIEW_H

#include <QOpenGLWidget>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLBuffer>
#include <QOpenGLTexture>

class TopView : public QOpenGLWidget {
    Q_OBJECT

    static const GLfloat TILE_X;
    static const GLfloat TILE_Y;

    public:
        TopView(QWidget *parent = 0);
        ~TopView();
        QSize sizeHint() const;

        static const int DEMO_OFFSET = 10;

    public slots:
        void onIconChange(QWidget *icon);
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
        QOpenGLShaderProgram *_shader;
        QOpenGLVertexArrayObject _vao;
        QOpenGLBuffer _vbo;
        QOpenGLBuffer _tvbo;
        QOpenGLTexture *_texture;
        QImage *_battery;
        QVector<GLfloat> _vertices;
        QVector<QVector2D> _uv;
        QColor _color;
        QColor _textcolor;
        QTimer *_timer;
        QTimer *_demotimer;
        int _colorid;
        int _timeid;
        QString _text;
        bool _scrollenabled;
        int _demoscrollpos;
};

#endif // TOPVIEW_H

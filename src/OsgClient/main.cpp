#include <glut.h>
#include <osg/Geode>
#include <osgUtil/SmoothingVisitor>
#include <osgViewer/Viewer>
#include <osg/ShapeDrawable>

class TeaPot : public osg::Drawable
{
public:
    TeaPot(double size = 1.0)
        :m_dSize(size)
    {
    }
    ~TeaPot()
    {
    
    }

    virtual osg::BoundingBox computeBoundingBox() const
    {
        osg::Vec3 min(-m_dSize, -m_dSize, -m_dSize);
        osg::Vec3 max(m_dSize, m_dSize, m_dSize);
        return osg::BoundingBox(min, max);
    }

    void drawImplementation(osg::RenderInfo& renderinfo) const
    {
        glFrontFace(GL_CW);
        glutWireTeapot(m_dSize);
        //glutSolidTeapot(m_dSize);
        glFrontFace(GL_CCW);
    }
private:
    double m_dSize;
};

int main(int argc, char* argv[])
{

    glutInit(&argc, argv);

    osg::ref_ptr<osg::Geode> root = new osg::Geode;
    root->addDrawable(new TeaPot(2.0));
    osgViewer::Viewer viewer;
    viewer.setSceneData(root.get());


    // right window + right slave camera
    {
        osg::ref_ptr<osg::GraphicsContext::Traits> traits = new osg::GraphicsContext::Traits;
        traits->x = 0;
        traits->y =  0;
        traits->width = 600;
        traits->height = 480;
        traits->windowDecoration = true;
        traits->doubleBuffer = true;
        traits->sharedContext = 0;
        traits->readDISPLAY();
        traits->setUndefinedScreenDetailsToDefaultScreen();

        osg::ref_ptr<osg::GraphicsContext> gc = osg::GraphicsContext::createGraphicsContext(traits.get());

        osg::ref_ptr<osg::Camera> camera = new osg::Camera;
        camera->setGraphicsContext(gc.get());
        camera->setViewport(new osg::Viewport(0, 0, traits->width, traits->height));
        GLenum buffer = traits->doubleBuffer ? GL_BACK : GL_FRONT;
        camera->setDrawBuffer(buffer);
        camera->setReadBuffer(buffer);

        // add this slave camera to the viewer, with a shift right of the projection matrix
        viewer.addSlave(camera.get(), osg::Matrixd::translate(0.0, 0.0, 0.0), osg::Matrixd());
    }
    return viewer.run();
}
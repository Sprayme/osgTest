#include <osg/Geode>
#include <osgUtil/SmoothingVisitor>
#include <osgViewer/Viewer>
#include <osg/ShapeDrawable>

int main(int argc, char* argv[])
{

    osg::ref_ptr<osg::Vec3Array> vertices = new osg::Vec3Array;
    vertices->push_back(osg::Vec3(0.0f, 0.0f, 1.0f));

    vertices->push_back(osg::Vec3(-0.5f, -0.5f, 0.0f));
    vertices->push_back(osg::Vec3(0.5f, -0.5f, 0.0f));
    vertices->push_back(osg::Vec3(0.5f, 0.5f, 0.0f));
    vertices->push_back(osg::Vec3(-0.5f, 0.5f, 0.0f));


    osg::ref_ptr<osg::DrawElementsUInt> indices = new osg::DrawElementsUInt(GL_TRIANGLES, 18);
    indices->push_back(0);
    indices->push_back(1);
    indices->push_back(2);

    indices->push_back(0);
    indices->push_back(2);
    indices->push_back(3);

    indices->push_back(0);
    indices->push_back(3);
    indices->push_back(4);

    indices->push_back(0);
    indices->push_back(1);
    indices->push_back(4);

    indices->push_back(1);
    indices->push_back(2);
    indices->push_back(3);

    indices->push_back(1);
    indices->push_back(3);
    indices->push_back(4);

    osg::ref_ptr<osg::Geometry> quad = new osg::Geometry;
    quad->setVertexArray(vertices.get());
    quad->addPrimitiveSet(indices.get());
    //osgUtil / SmoothingVisitor
    osgUtil::SmoothingVisitor::smooth(*quad);

    /*osg::ref_ptr<osg::Vec3Array> vertices = new osg::Vec3Array;
    vertices->push_back(osg::Vec3(0.0f, 0.0f, 0.0f));
    vertices->push_back(osg::Vec3(1.0f, 0.0f, 0.0f));
    vertices->push_back(osg::Vec3(1.0f, 1.0f, 0.0f));
    vertices->push_back(osg::Vec3(0.0f, 1.0f, 0.0f));

    osg::ref_ptr<osg::Vec3Array> normals = new osg::Vec3Array;
    normals->push_back(osg::Vec3(0.0f, -1.0f, 0.0f));

    osg::ref_ptr<osg::Vec4Array> colors = new osg::Vec4Array;
    colors->push_back(osg::Vec4(1.0f, 0.0f, 0.0f, 1.0f));
    colors->push_back(osg::Vec4(0.0f, 1.0f, 0.0f, 1.0f));
    colors->push_back(osg::Vec4(0.0f, 0.0f, 1.0f, 1.0f));
    colors->push_back(osg::Vec4(1.0f, 1.0f, 1.0f, 1.0f));

    osg::ref_ptr<osg::Geometry> quad = new osg::Geometry;
    quad->setVertexArray(vertices.get());

    quad->setNormalArray(normals.get());
    quad->setNormalBinding(osg::Geometry::AttributeBinding::BIND_OVERALL);

    quad->setColorArray(colors.get());
    quad->setColorBinding(osg::Geometry::AttributeBinding::BIND_PER_VERTEX);

    quad->addPrimitiveSet(new osg::DrawArrays(GL_QUADS, 0, 4));
    */

    osg::ref_ptr<osg::Geode> root = new osg::Geode;
    root->addDrawable(quad.get());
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
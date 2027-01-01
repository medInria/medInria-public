#pragma once
/*=========================================================================

medInria

Copyright (c) INRIA 2013 - 2020. All rights reserved.
See LICENSE.txt for details.

This software is distributed WITHOUT ANY WARRANTY; without even
the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
PURPOSE.

=========================================================================*/

#include <medVtkFibersDataPluginExport.h>
#include <vtkXMLCompositeDataReader.h>
#include <vtkVersionMacros.h>
#include <string>

class vtkFiberDataSet;
class vtkPolyData;

class MEDVTKFIBERSDATAPLUGIN_EXPORT vtkXMLFiberDataSetReader : public vtkXMLCompositeDataReader
{
public:
    static vtkXMLFiberDataSetReader* New();
    vtkTypeMacro(vtkXMLFiberDataSetReader,vtkXMLCompositeDataReader)
    void PrintSelf(ostream& os, vtkIndent indent);

    // Description:
    // Get the output data object for a port on this algorithm.
    vtkFiberDataSet* GetOutput();
    vtkFiberDataSet* GetOutput(int);

protected:
    vtkXMLFiberDataSetReader();
    ~vtkXMLFiberDataSetReader();

    // Read the XML element for the subtree of a the composite dataset.
    // dataSetIndex is used to rank the leaf nodes in an inorder traversal.
    virtual void ReadComposite(vtkXMLDataElement* element,
                               vtkCompositeDataSet* composite, const char* filePath,
                               unsigned int &dataSetIndex);

    // Get the name of the data set being read.
    virtual const char* GetDataSetName();

    virtual int FillOutputPortInformation(int, vtkInformation* info);

    // VTK 9.7 added two pure virtuals to vtkXMLCompositeDataReader that did not
    // exist in 9.6 at all: CreateMetaData() and SyncCompositeDataArraySelections().
    // Without overrides this class is abstract and cannot be instantiated
    // ("invalid new-expression of abstract class type").
    //
    // Both back new composite-metadata / array-selection-syncing features that
    // this reader never participated in, so empty bodies reproduce exactly the
    // behaviour it had under VTK 9.6.
#if VTK_VERSION_NUMBER >= VTK_VERSION_CHECK(9, 7, 0)
    void CreateMetaData(vtkXMLDataElement*) override {}
    void SyncCompositeDataArraySelections(
        vtkCompositeDataSet*, vtkXMLDataElement*, const std::string&) override {}
#endif

    virtual int RequestDataObject(vtkInformation* request,
                                  vtkInformationVector** inputVector,
                                  vtkInformationVector* outputVector);

    void GenerateLocalColors(vtkPolyData *data);
    void GenerateGlobalColors(vtkPolyData *data);

private:
    vtkXMLFiberDataSetReader(const vtkXMLFiberDataSetReader&);  // Not implemented.
    void operator=(const vtkXMLFiberDataSetReader&);  // Not implemented.
};


#include <Terrain/QuadTree.h>


bool QuadTreeInitialize(struct QuadTreeType * QuadTree, struct TerrainType * Terrain)
{
	int vertexCount;
	float centerX, centerZ, width;

	// Get the number of vertices in the terrain vertex array
	vertexCount = Terrain->VertexCount;

	// Store the total triangle count for the vertex list
	QuadTree->triangleCount = vertexCount / 3;

	// Create a vertex array to hold all of the terrain vertices
	QuadTree->vertexList = (struct VertexType*)malloc(sizeof(struct VertexType) * vertexCount);
	
	if(!QuadTree->vertexList)
		return false;

	// Copy the terrain vertices into the vertex list
	memcpy(QuadTree->vertexList, Terrain->Vertices, sizeof(struct VertexType) * vertexCount);

	// Calculate the center x,z and the width of the mesh
	QuadTreeCalculateMeshDimensions(QuadTree, vertexCount, &centerX, &centerZ, &width);

	// Create the parent node for the quad tree
	QuadTree->parentNode = (struct NodeType*)malloc(sizeof(struct NodeType));
	if(!QuadTree->parentNode)
		return false;

	// Recursively build the quad tree based on the vertex list data and mesh dimensions
	QuadTreeCreateNode(QuadTree, QuadTree->parentNode, centerX, centerZ, width);

	// Release the vertex list since the quad tree now has the vertices in each node
	if(QuadTree->vertexList)
		Delete(QuadTree->vertexList);

	return true;
}

void QuadTreeDestroy(struct QuadTreeType * QuadTree)
{
	// Recursively release the quad tree data
	if (QuadTree->parentNode)
	{
		QuadTreeReleaseNode(QuadTree->parentNode);
		Delete(QuadTree->parentNode);
	}
}


void QuadTreeRender(struct QuadTreeType * QuadTree, struct FrustumType * Frustum)
{
	// Reset the number of triangles that are drawn for this frame
	QuadTree->drawCount = 0;

	// Render each node that is visible starting at the parent node and moving down the tree
	QuadTreeRenderNode(QuadTree, QuadTree->parentNode, Frustum);
}

void QuadTreeCalculateMeshDimensions(struct QuadTreeType * QuadTree, int vertexCount, float * centerX, float * centerZ, float * meshWidth)
{
	int i;
	float maxWidth, maxDepth, minWidth, minDepth, width, depth, maxX, maxZ;

	// Initialize the center position of the mesh to zero
	*centerX = 0.0f;
	*centerZ = 0.0f;

	// Sum all the vertices in the mesh
	for(i=0; i<vertexCount; i++)
	{
		*centerX += QuadTree->vertexList[i].Position.x;
		*centerZ += QuadTree->vertexList[i].Position.z;
	}

	// And then divide it by the number of vertices to find the mid-point of the mesh
	*centerX = *centerX / (float)vertexCount;
	*centerZ = *centerZ / (float)vertexCount;

	// Initialize the maximum and minimum size of the mesh
	maxWidth = 0.0f;
	maxDepth = 0.0f;

	minWidth = fabsf(QuadTree->vertexList[0].Position.x - *centerX);
	minDepth = fabsf(QuadTree->vertexList[0].Position.z - *centerZ);

	// Go through all the vertices and find the maximum and minimum width and depth of the mesh
	for(i=0; i<vertexCount; i++)
	{
		width = fabsf(QuadTree->vertexList[i].Position.x - *centerX);	
		depth = fabsf(QuadTree->vertexList[i].Position.z - *centerZ);	

		if(width > maxWidth) { maxWidth = width; }
		if(depth > maxDepth) { maxDepth = depth; }
		if(width < minWidth) { minWidth = width; }
		if(depth < minDepth) { minDepth = depth; }
	}

	// Find the absolute maximum value between the min and max depth and width
	maxX = (float)max(fabs(minWidth), fabs(maxWidth));
	maxZ = (float)max(fabs(minDepth), fabs(maxDepth));
	
	// Calculate the maximum diameter of the mesh
	*meshWidth = max(maxX, maxZ) * 2.0f;
}


void QuadTreeCreateNode(struct QuadTreeType * QuadTree, struct NodeType* node, float positionX, float positionZ, float width)
{
	int numTriangles, i, count, vertexCount, index, vertexIndex;
	float offsetX, offsetZ;
	struct VertexType* vertices;
	GLubyte * indices;
	bool result;
	//D3D11_BUFFER_DESC verticesDesc, indicesDesc;
    //D3D11_SUBRESOURCE_DATA vertexData, indexData;

	
	// Store the node position and size
	node->positionX = positionX;
	node->positionZ = positionZ;
	node->width = width;

	// Initialize the triangle count to zero for the node
	node->triangleCount = 0;

	// Initialize the vertex and index buffer to null
	node->vertices = 0;
	node->indices = 0;

	// Initialize the vertex array to null
	node->vertexArray = 0;

	// Initialize the children nodes of this node to null
	node->nodes[0] = 0;
	node->nodes[1] = 0;
	node->nodes[2] = 0;
	node->nodes[3] = 0;

	// Count the number of triangles that are inside this node
	numTriangles = QuadTreeCountTriangles(QuadTree, positionX, positionZ, width);

	// Case 1: If there are no triangles in this node then return as it is empty and requires no processing
	if(numTriangles == 0)
	{
		return;
	}

	// Case 2: If there are too many triangles in this node then split it into four equal sized smaller tree nodes
	if(numTriangles > QUADTREE_MAX_TRIANGLES)
	{
		for(i=0; i<4; i++)
		{
			// Calculate the position offsets for the new child node
			offsetX = (((i % 2) < 1) ? -1.0f : 1.0f) * (width / 4.0f);
			offsetZ = (((i % 4) < 2) ? -1.0f : 1.0f) * (width / 4.0f);

			// See if there are any triangles in the new node
			count = QuadTreeCountTriangles(QuadTree, (positionX + offsetX), (positionZ + offsetZ), (width / 2.0f));
			if(count > 0)
			{
				// If there are triangles inside where this new node would be then create the child node
				node->nodes[i] = (struct NodeType*)malloc(sizeof(struct NodeType));

				// Extend the tree starting from this new child node now.
				QuadTreeCreateNode(QuadTree, node->nodes[i], (positionX + offsetX), (positionZ + offsetZ), (width / 2.0f));
			}
		}

		return;
	}

	// Case 3: If this node is not empty and the triangle count for it is less than the max then 
	// this node is at the bottom of the tree so create the list of triangles to store in it
	node->triangleCount = numTriangles;

	// Calculate the number of vertices
	vertexCount = numTriangles * 3;

	// Create the vertex array
	vertices = (struct VertexType*)malloc(sizeof(struct VertexType) * vertexCount);

	// Create the index array
	indices = (GLubyte*)malloc(sizeof(GLubyte) * vertexCount);

	// Create the vertex array
	node->vertexArray = (struct Vector3f*)malloc(sizeof(struct Vector3f) * vertexCount);

	// Initialize the index for this new vertex and index array
	index = 0;

	// Go through all the triangles in the vertex list
	for(i=0; i<QuadTree->triangleCount; i++)
	{
		// If the triangle is inside this node then add it to the vertex array
		result = QuadTreeIsTriangleContained(QuadTree, i, positionX, positionZ, width);
		if(result == true)
		{
			// Calculate the index into the terrain vertex list
			vertexIndex = i * 3;

			// Get the three vertices of this triangle from the vertex list
			Vector3fCopy(&vertices[index].Position, &QuadTree->vertexList[vertexIndex].Position);
			Vector2fCopy(&vertices[index].Texture, &QuadTree->vertexList[vertexIndex].Texture);
			Vector3fCopy(&vertices[index].Normal, &QuadTree->vertexList[vertexIndex].Normal);
			indices[index] = index;

			// Also store the vertex position information in the node vertex array
			node->vertexArray[index].x = QuadTree->vertexList[vertexIndex].Position.x;
			node->vertexArray[index].y = QuadTree->vertexList[vertexIndex].Position.y;
			node->vertexArray[index].z = QuadTree->vertexList[vertexIndex].Position.z;

			// Increment the indexes
			index++;
			vertexIndex++;

			// Do the same for the next point
			Vector3fCopy(&vertices[index].Position, &QuadTree->vertexList[vertexIndex].Position);
			Vector2fCopy(&vertices[index].Texture, &QuadTree->vertexList[vertexIndex].Texture);
			Vector3fCopy(&vertices[index].Normal, &QuadTree->vertexList[vertexIndex].Normal);
			indices[index] = index;
			node->vertexArray[index].x = QuadTree->vertexList[vertexIndex].Position.x;
			node->vertexArray[index].y = QuadTree->vertexList[vertexIndex].Position.y;
			node->vertexArray[index].z = QuadTree->vertexList[vertexIndex].Position.z;
			index++;
			vertexIndex++;
			
			// Do the same for the next point also
			Vector3fCopy(&vertices[index].Position, &QuadTree->vertexList[vertexIndex].Position);
			Vector2fCopy(&vertices[index].Texture, &QuadTree->vertexList[vertexIndex].Texture);
			Vector3fCopy(&vertices[index].Normal, &QuadTree->vertexList[vertexIndex].Normal);
			indices[index] = index;
			node->vertexArray[index].x = QuadTree->vertexList[vertexIndex].Position.x;
			node->vertexArray[index].y = QuadTree->vertexList[vertexIndex].Position.y;
			node->vertexArray[index].z = QuadTree->vertexList[vertexIndex].Position.z;
			index++;
		}
	}

	// Set up the description of the vertex buffer
    /*verticesDesc.Usage = D3D11_USAGE_DEFAULT;
    verticesDesc.ByteWidth = sizeof(VertexType) * vertexCount;
    verticesDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    verticesDesc.CPUAccessFlags = 0;
    verticesDesc.MiscFlags = 0;
	verticesDesc.StructureByteStride = 0;

	// Give the subresource structure a pointer to the vertex data
    vertexData.pSysMem = vertices;
	vertexData.SysMemPitch = 0;
	vertexData.SysMemSlicePitch = 0;

	// Now finally create the vertex buffer.
    device->CreateBuffer(&verticesDesc, &vertexData, &node->vertices);

	// Set up the description of the index buffer
    indicesDesc.Usage = D3D11_USAGE_DEFAULT;
    indicesDesc.ByteWidth = sizeof(unsigned long) * vertexCount;
    indicesDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    indicesDesc.CPUAccessFlags = 0;
    indicesDesc.MiscFlags = 0;
	indicesDesc.StructureByteStride = 0;

	// Give the subresource structure a pointer to the index data
    indexData.pSysMem = indices;
	indexData.SysMemPitch = 0;
	indexData.SysMemSlicePitch = 0;

	// Create the index buffer
	device->CreateBuffer(&indicesDesc, &indexData, &node->indices);*/

	// Release the vertex and index arrays now that the data is stored in the buffers in the node
	Delete(vertices);
	Delete(indices);

	return;
}


int QuadTreeCountTriangles(struct QuadTreeType * QuadTree, float positionX, float positionZ, float width)
{
	int count, i;
	bool result;


	// Initialize the count to zero
	count = 0;

	// Go through all the triangles in the entire mesh and check which ones should be inside this node
	for(i=0; i<QuadTree->triangleCount; i++)
	{
		// If the triangle is inside the node then increment the count by one
		result = QuadTreeIsTriangleContained(QuadTree, i, positionX, positionZ, width);
		if(result == true)
		{
			count++;
		}
	}

	return count;
}


bool QuadTreeIsTriangleContained(struct QuadTreeType * QuadTree, int index, float positionX, float positionZ, float width)
{
	float radius;
	int vertexIndex;
	float x1, z1, x2, z2, x3, z3;
	float minimumX, maximumX, minimumZ, maximumZ;


	// Calculate the radius of this node
	radius = width / 2.0f;

	// Get the index into the vertex list
	vertexIndex = index * 3;

	// Get the three vertices of this triangle from the vertex list
	x1 = QuadTree->vertexList[vertexIndex].Position.x;
	z1 = QuadTree->vertexList[vertexIndex].Position.z;
	vertexIndex++;
	
	x2 = QuadTree->vertexList[vertexIndex].Position.x;
	z2 = QuadTree->vertexList[vertexIndex].Position.z;
	vertexIndex++;

	x3 = QuadTree->vertexList[vertexIndex].Position.x;
	z3 = QuadTree->vertexList[vertexIndex].Position.z;

	// Check to see if the minimum of the x coordinates of the triangle is inside the node
	minimumX = min(x1, min(x2, x3));
	if(minimumX > (positionX + radius))
	{
		return false;
	}

	// Check to see if the maximum of the x coordinates of the triangle is inside the node
	maximumX = max(x1, max(x2, x3));
	if(maximumX < (positionX - radius))
	{
		return false;
	}

	// Check to see if the minimum of the z coordinates of the triangle is inside the node
	minimumZ = min(z1, min(z2, z3));
	if(minimumZ > (positionZ + radius))
	{
		return false;
	}

	// Check to see if the maximum of the z coordinates of the triangle is inside the node
	maximumZ = max(z1, max(z2, z3));
	if(maximumZ < (positionZ - radius))
	{
		return false;
	}

	return true;
}


void QuadTreeReleaseNode(struct NodeType* node)
{
	int i;


	// Recursively go down the tree and release the bottom nodes first
	for(i=0; i<4; i++)
	{
		if(node->nodes[i] != 0)
		{
			QuadTreeReleaseNode(node->nodes[i]);
		}
	}

	// Release the vertex buffer for this node
	if(node->vertices)
	{
		Delete(node->vertices);
	}

	// Release the index buffer for this node
	if(node->indices)
	{
		Delete(node->indices);
	}

	// Release the vertex array for this node
	if(node->vertexArray)
	{
		Delete(node->vertexArray)
	}

	// Release the four child nodes
	for(i=0; i<4; i++)
	{
		if(node->nodes[i])
		{
			Delete(node->nodes[i]);
		}
	}
}


void QuadTreeRenderNode(struct QuadTreeType * QuadTree, struct NodeType* node, struct FrustumType * Frustum)
{
	bool result;
	int count, i;//, indexCount;
	unsigned int stride, offset;


	// Check to see if the node can be viewed, height doesn't matter in a quad tree
	result = FrustumCheckCube(Frustum, node->positionX, 0.0f, node->positionZ, (node->width / 2.0f));

	// If it can't be seen then none of its children can either so don't continue down the tree, this is where the speed is gained
	if(!result)
	{
		return;
	}

	// If it can be seen then check all four child nodes to see if they can also be seen
	count = 0;
	for(i=0; i<4; i++)
	{
		if(node->nodes[i] != 0)
		{
			count++;
			QuadTreeRenderNode(QuadTree, node->nodes[i], Frustum);
		}
	}

	// If there were any children nodes then there is no need to continue as parent nodes won't contain any triangles to render
	if(count != 0)
	{
		return;
	}

	// Otherwise if this node can be seen and has triangles in it then render these triangles

	// Set vertex buffer stride and offset
    stride = sizeof(struct VertexType); 
	offset = 0;

	glColor3ub(255, 255, 255);

	// So slow, only for test
	for (i = 0; i < node->triangleCount; i++)
	{
		glBegin(GL_TRIANGLE_STRIP);
			glVertex2i(Left, Top);					glNormal3f();
			glVertex2i(Left + Width, Top);			glNormal3f();
			glVertex2i(Left, Top + Height);			glNormal3f();
			glVertex2i(Left + Width, Top + Height);	glNormal3f();
		glEnd();	
	}

	// Set the vertex buffer to active in the input assembler so it can be rendered
	/*deviceContext->IASetVertexBuffers(0, 1, &node->vertices, &stride, &offset);

    // Set the index buffer to active in the input assembler so it can be rendered
    deviceContext->IASetIndexBuffer(node->indices, DXGI_FORMAT_R32_UINT, 0);

    // Set the type of primitive that should be rendered from this vertex buffer, in this case triangles
	deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// Determine the number of indices in this node
	indexCount = node->triangleCount * 3;

	// Call the terrain shader to render the polygons in this node
	shader->RenderShader(deviceContext, indexCount);
*/
	// Increase the count of the number of polygons that have been rendered during this frame
	QuadTree->drawCount += node->triangleCount;

	return;
}


bool QuadTreeGetHeightAtPosition(struct QuadTreeType * QuadTree, float positionX, float positionZ, float * height)
{
	float meshMinX, meshMaxX, meshMinZ, meshMaxZ;


	meshMinX = QuadTree->parentNode->positionX - (QuadTree->parentNode->width / 2.0f);
	meshMaxX = QuadTree->parentNode->positionX + (QuadTree->parentNode->width / 2.0f);

	meshMinZ = QuadTree->parentNode->positionZ - (QuadTree->parentNode->width / 2.0f);
	meshMaxZ = QuadTree->parentNode->positionZ + (QuadTree->parentNode->width / 2.0f);

	// Make sure the coordinates are actually over a polygon
	if((positionX < meshMinX) || (positionX > meshMaxX) || (positionZ < meshMinZ) || (positionZ > meshMaxZ))
	{
		return false;
	}

	// Find the node which contains the polygon for this position
	QuadTreeFindNode(QuadTree->parentNode, positionX, positionZ, height);
	
	return true;
}


void QuadTreeFindNode(struct NodeType* node, float x, float z, float * height)
{
	float xMin, xMax, zMin, zMax;
	int count, i, index;
	float vertex1[3], vertex2[3], vertex3[3];
	bool foundHeight;


	// Calculate the dimensions of this node
	xMin = node->positionX - (node->width / 2.0f);
	xMax = node->positionX + (node->width / 2.0f);

	zMin = node->positionZ - (node->width / 2.0f);
	zMax = node->positionZ + (node->width / 2.0f);

	// See if the x and z coordinate are in this node, if not then stop traversing this part of the tree
	if((x < xMin) || (x > xMax) || (z < zMin) || (z > zMax))
	{
		return;
	}

	// If the coordinates are in this node then check first to see if children nodes exist
	count = 0;

	for(i=0; i<4; i++)
	{
		if(node->nodes[i] != 0)
		{
			count++;
			QuadTreeFindNode(node->nodes[i], x, z, height);
		}
	}

	// If there were children nodes then return since the polygon will be in one of the children
	if(count > 0)
	{
		return;
	}

	// If there were no children then the polygon must be in this node.  Check all the polygons in this node to find 
	// the height of which one the polygon we are looking for
	for(i=0; i<node->triangleCount; i++)
	{
		index = i * 3;
		vertex1[0] = node->vertexArray[index].x;
		vertex1[1] = node->vertexArray[index].y;
		vertex1[2] = node->vertexArray[index].z;

		index++;
		vertex2[0] = node->vertexArray[index].x;
		vertex2[1] = node->vertexArray[index].y;
		vertex2[2] = node->vertexArray[index].z;

		index++;
		vertex3[0] = node->vertexArray[index].x;
		vertex3[1] = node->vertexArray[index].y;
		vertex3[2] = node->vertexArray[index].z;

		// Check to see if this is the polygon we are looking for
		foundHeight = QuadTreeCheckHeightOfTriangle(x, z, height, vertex1, vertex2, vertex3);

		// If this was the triangle then quit the function and the height will be returned to the calling function
		if(foundHeight)
		{
			return;
		}
	}

	return;
}


bool QuadTreeCheckHeightOfTriangle(float x, float z, float * height, float v0[3], float v1[3], float v2[3])
{
	float startVector[3], directionVector[3], edge1[3], edge2[3], normal[3];
	float Q[3], e1[3], e2[3], e3[3], edgeNormal[3], temp[3];
	float magnitude, D, denominator, numerator, t, determinant;

	// Starting position of the ray that is being cast
	startVector[0] = x;
	startVector[1] = 0.0f;
	startVector[2] = z;

	// The direction the ray is being cast
	directionVector[0] =  0.0f;
	directionVector[1] = -1.0f;
	directionVector[2] =  0.0f;

	// Calculate the two edges from the three points given
	edge1[0] = v1[0] - v0[0];
	edge1[1] = v1[1] - v0[1];
	edge1[2] = v1[2] - v0[2];

	edge2[0] = v2[0] - v0[0];
	edge2[1] = v2[1] - v0[1];
	edge2[2] = v2[2] - v0[2];

	// Calculate the normal of the triangle from the two edges
	normal[0] = (edge1[1] * edge2[2]) - (edge1[2] * edge2[1]);
	normal[1] = (edge1[2] * edge2[0]) - (edge1[0] * edge2[2]);
	normal[2] = (edge1[0] * edge2[1]) - (edge1[1] * edge2[0]);

	magnitude = (float)sqrt((normal[0] * normal[0]) + (normal[1] * normal[1]) + (normal[2] * normal[2]));
	normal[0] = normal[0] / magnitude;
	normal[1] = normal[1] / magnitude;
	normal[2] = normal[2] / magnitude;

	// Find the distance from the origin to the plane
	D = ((-normal[0] * v0[0]) + (-normal[1] * v0[1]) + (-normal[2] * v0[2]));

	// Get the denominator of the equation
	denominator = ((normal[0] * directionVector[0]) + (normal[1] * directionVector[1]) + (normal[2] * directionVector[2]));

	// Make sure the result doesn't get too close to zero to prevent divide by zero
	if(fabs(denominator) < 0.0001f)
	{
		return false;
	}

	// Get the numerator of the equation
	numerator = -1.0f * (((normal[0] * startVector[0]) + (normal[1] * startVector[1]) + (normal[2] * startVector[2])) + D);

	// Calculate where we intersect the triangle
	t = numerator / denominator;

	// Find the intersection vector
	Q[0] = startVector[0] + (directionVector[0] * t);
	Q[1] = startVector[1] + (directionVector[1] * t);
	Q[2] = startVector[2] + (directionVector[2] * t);

	// Find the three edges of the triangle
	e1[0] = v1[0] - v0[0];
	e1[1] = v1[1] - v0[1];
	e1[2] = v1[2] - v0[2];

	e2[0] = v2[0] - v1[0];
	e2[1] = v2[1] - v1[1];
	e2[2] = v2[2] - v1[2];

	e3[0] = v0[0] - v2[0];
	e3[1] = v0[1] - v2[1];
	e3[2] = v0[2] - v2[2];

	// Calculate the normal for the first edge
	edgeNormal[0] = (e1[1] * normal[2]) - (e1[2] * normal[1]);
	edgeNormal[1] = (e1[2] * normal[0]) - (e1[0] * normal[2]);
	edgeNormal[2] = (e1[0] * normal[1]) - (e1[1] * normal[0]);

	// Calculate the determinant to see if it is on the inside, outside, or directly on the edge
	temp[0] = Q[0] - v0[0];
	temp[1] = Q[1] - v0[1];
	temp[2] = Q[2] - v0[2];

	determinant = ((edgeNormal[0] * temp[0]) + (edgeNormal[1] * temp[1]) + (edgeNormal[2] * temp[2]));

	// Check if it is outside
	if(determinant > 0.001f)
	{
		return false;
	}

	// Calculate the normal for the second edge
	edgeNormal[0] = (e2[1] * normal[2]) - (e2[2] * normal[1]);
	edgeNormal[1] = (e2[2] * normal[0]) - (e2[0] * normal[2]);
	edgeNormal[2] = (e2[0] * normal[1]) - (e2[1] * normal[0]);

	// Calculate the determinant to see if it is on the inside, outside, or directly on the edge
	temp[0] = Q[0] - v1[0];
	temp[1] = Q[1] - v1[1];
	temp[2] = Q[2] - v1[2];

	determinant = ((edgeNormal[0] * temp[0]) + (edgeNormal[1] * temp[1]) + (edgeNormal[2] * temp[2]));

	// Check if it is outside
	if(determinant > 0.001f)
	{
		return false;
	}

	// Calculate the normal for the third edge
	edgeNormal[0] = (e3[1] * normal[2]) - (e3[2] * normal[1]);
	edgeNormal[1] = (e3[2] * normal[0]) - (e3[0] * normal[2]);
	edgeNormal[2] = (e3[0] * normal[1]) - (e3[1] * normal[0]);

	// Calculate the determinant to see if it is on the inside, outside, or directly on the edge
	temp[0] = Q[0] - v2[0];
	temp[1] = Q[1] - v2[1];
	temp[2] = Q[2] - v2[2];

	determinant = ((edgeNormal[0] * temp[0]) + (edgeNormal[1] * temp[1]) + (edgeNormal[2] * temp[2]));

	// Check if it is outside
	if(determinant > 0.001f)
	{
		return false;
	}

	// Now we have our height
	*height = Q[1];

	return true;
}

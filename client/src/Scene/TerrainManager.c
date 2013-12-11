////////////////////////////////////////////////////////////
// Headers
////////////////////////////////////////////////////////////
#include <Scene/TerrainManager.h>
#include <System/IOHelper.h>
#include <System/Memory/General.h>
#include <Graphics/Device.h> //todo: remove this

////////////////////////////////////////////////////////////
// Internal Data
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// Terrain list structure
//              Each index will have one of nine maps belonging
//              to the world map. (e.g):
//
//              0  1  2
//              3  4  5
//              6  7  8
//
//              The 4th index is the current block, the 1, 3, 5
//              and 7 indices are potential blocks. The system caches
//              the maps to generate a dynamic continuous world.
////////////////////////////////////////////////////////////

struct TerrainType * TerrainBlock[9];
uint32                           TerrainBlockSize;
uint32                           TerrainBlockWidth;
uint32                           TerrainBlockHeight;

////////////////////////////////////////////////////////////
// Terrain block index structure
//              By each file (.map) there is a position on an array
//              that specifies the real position on the world map.
//              The world map is delimited by the size of terrain
//              block width and height. (e.g):
//
//              TerrainBlockWidth = 4; TerrainBlockHeight = 4;
//
//              11       1       2       9
//               6       5       7       8
//               3      10       0      15
//               4      14      12      13
//
//              So, for example, 4.map will be in the position 12,
//              near to 3 (pos: 8), 10 (pos: 9) and 14 (pos: 13)
////////////////////////////////////////////////////////////

uint32 * TerrainBlockIndices = NULL;
bool     TerrainIndexUpdated = true;

////////////////////////////////////////////////////////////
/// Save the terrain indices
////////////////////////////////////////////////////////////
void TerrainIndexSave()
{
        FILE * File;

        if (fopen(&File, "data/terrain/terrain_index.raw", "wb+"))
        {
                fwrite(&TerrainBlockSize,   sizeof(uint32), 1, File);
                fwrite(&TerrainBlockWidth,  sizeof(uint32), 1, File);
                fwrite(&TerrainBlockHeight, sizeof(uint32), 1, File);
                fwrite(TerrainBlockIndices, sizeof(uint32), TerrainBlockWidth * TerrainBlockHeight, File);
                fclose(File);
        }
}

////////////////////////////////////////////////////////////
/// Initialize the terrain manager
////////////////////////////////////////////////////////////
bool TerrainManagerInitialize()
{
        // Initialize terrains indices
        if (TerrainBlockIndices == NULL)
        {
                FILE * File;

                if (!fopen(&File, "data/terrain/terrain.descriptor", "rb"))
                {
                        return false;
                }

                fread(&TerrainBlockSize, sizeof(uint32), 1, File);

                fread(&TerrainBlockWidth, sizeof(uint32), 1, File);

                fread(&TerrainBlockHeight, sizeof(uint32), 1, File);

                TerrainBlockIndices = (uint32*)Allocate(TerrainBlockWidth * TerrainBlockHeight * sizeof(uint32));

                fread(TerrainBlockIndices, sizeof(uint32), TerrainBlockWidth * TerrainBlockHeight, File);

                // Close the file
                fclose(File);
        }
        
        return true;
}

////////////////////////////////////////////////////////////
/// Destroy the terrain manager
////////////////////////////////////////////////////////////
void TerrainManagerDestroy()
{
        uint32 i;

        // Delete the terrain block indices
        if (TerrainBlockIndices)
        {
                if (!TerrainIndexUpdated)
                {
                        TerrainIndexSave();
                }
                Deallocate(TerrainBlockIndices);
        }


        // Delete any loaded terrain
        for (i = 0; i < 9; ++i) {
                if (TerrainBlock[i] != NULL) {
                        // TerrainDestroy(TerrainBlock[i]);
                        Deallocate(TerrainBlock[i]);
                }
        }
}

////////////////////////////////////////////////////////////
/// Append a terrain block and loads it
////////////////////////////////////////////////////////////
bool TerrainManagerCreate(uint32 Index, struct TerrainType * Terrain)
{
	char FilePath[0xFF];

	Terrain->Index = Index;

	////////
	
	TerrainBlock[TerrainBlockIndices[Index]] = Terrain;

        sprintf(FilePath, "data/terrain/%d.raw", Index);

		return TerrainInitialize(Terrain, FilePath);
}

////////////////////////////////////////////////////////////
/// Load dynamically a terrain
////////////////////////////////////////////////////////////
bool TerrainManagerLoad(uint32 Index)
{
	// todo
        char FilePath[0xFF];

        //#if TERRAIN_LOAD_MODE == TERRAIN_LOAD_FROM_FILE
        sprintf(FilePath, "data/terrain/%d.raw", Index);
        //Debug
        //TerrainBlock[TerrainBlockIndices[Index]] = (struct TerrainType*)Allocate(sizeof(struct TerrainType));
        TerrainLoadFromFile(TerrainBlock[TerrainBlockIndices[Index]], FilePath);//, TerrainBlockSize);

        //#elif TERRAIN_LOAD_MODE == TERRAIN_LOAD_FROM_MEMORY
        //      TerrainLoadFromMemory();
        //#else
        //#     error No terrain loading method defined
        //#endif

        return true; //TerrainCreate(TerrainBlock[TerrainBlockIndices[Index]]);
}

////////////////////////////////////////////////////////////
/// Save in a file or memory dynamically a terrain
////////////////////////////////////////////////////////////
bool TerrainManagerSave(uint32 Index)
{

        return true;
}

////////////////////////////////////////////////////////////
/// Get terrain by id
////////////////////////////////////////////////////////////
struct TerrainType * TerrainManagerGet(uint32 Index)
{
        return TerrainBlock[TerrainBlockIndices[Index]];
}

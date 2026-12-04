#pragma once
#include "Engine/Prerequisites.h"
#include "Rendering/InputLayout.h"

/**
 * @class ShaderProgram
 * @brief Administra la creación y ejecución de programas de shaders.
 *
 * Esta clase permite cargar, compilar, crear y utilizar shaders
 * de vértices y píxeles mediante Direct3D 11. También administra
 * el Input Layout asociado al programa de shaders.
 */
class Device;
class DeviceContext;
class LayoutBuilder;

class
ShaderProgram {
public:

    /**
     * @brief Constructor predeterminado de ShaderProgram.
	 * y destructor predeterminado de ShaderProgram.
     */
    ShaderProgram() = default;

    ~ShaderProgram() = default;

    /**
     * @brief Inicializa el programa de shaders.
     *
     * @param device Dispositivo gráfico utilizado para crear los shaders.
     * @param fileName Nombre del archivo que contiene el código de los shaders.
     * @param layoutBuilder Constructor utilizado para definir el Input Layout.
     * @return HRESULT Resultado de la operación de inicialización.
     */
    HRESULT
    init(Device& device, const std::string& fileName, LayoutBuilder layoutBuilder);

    //Actualiza el programa de shaders con un nuevo archivo de código
    void
    update();

    //Renderiza el programa de shaders utilizando el contexto del disparo
    void
    render(DeviceContext& deviceContext);

    //configura pero con un shader específico
    void
    render(DeviceContext& deviceContext, ShaderType type);

    //El destructor para liberar los recursos del programa 
    void
    destroy();

    /**
     * @brief Crea el Input Layout del programa de shaders.
     *
     * @param device Dispositivo gráfico utilizado para crear el Input Layout.
     * @param layoutBuilder Constructor que contiene la configuración del Input Layout.
     * @return HRESULT Resultado de la operación de creación.
     */
    HRESULT
    CreateInputLayout(Device& device, LayoutBuilder);

    /**
     * @brief Crea un shader del tipo especificado.
     *
     * @param device Dispositivo gráfico utilizado para crear el shader.
     * @param type Tipo de shader que se desea crear.
     * @return HRESULT Resultado de la operación de creación.
     */
    HRESULT
    CreateShader(Device& device, ShaderType type);

    /**
     * @brief Crea un shader utilizando un archivo específico.
     *
     * @param device Dispositivo gráfico utilizado para crear el shader.
     * @param type Tipo de shader que se desea crear.
     * @param fileName Nombre del archivo que contiene el código del shader.
     * @return HRESULT Resultado de la operación de creación.
     */
    HRESULT
    CreateShader(Device& device, ShaderType type, const std::string& fileName);

    /**
     * @brief Compila un shader a partir de un archivo.
     *
     * @param szFileName Nombre del archivo que contiene el código del shader.
     * @param szEntryPoint Nombre de la función de entrada del shader.
     * @param szShaderModel Modelo de shader utilizado para la compilación.
     * @param ppBlobOut Puntero donde se almacena el resultado de la compilación.
     * @return HRESULT Resultado de la operación de compilación.
     */
    HRESULT
    CompileShaderFromFile(char* szFileName,
                          LPCSTR szEntryPoint,
                          LPCSTR szShaderModel,
                          ID3DBlob** ppBlobOut);

public:

    //punteros a los shaders 
    ID3D11VertexShader* m_VertexShader = nullptr;

    //Puntero al sheder de pixeles 
    ID3D11PixelShader* m_PixelShader = nullptr;

    //Objeto que representa la estructura de distribución de los datos
    InputLayout m_inputLayout;

private:

    //Nombre del archivo que contiene el código de los shaders
    std::string m_shaderFileName;

    //Buffer que alamacena los datos compilados del shader
    ID3DBlob* m_vertexShaderData = nullptr;

    //Almacena los datos compilados del shader de píxeles 
    ID3DBlob* m_pixelShaderData = nullptr;
};
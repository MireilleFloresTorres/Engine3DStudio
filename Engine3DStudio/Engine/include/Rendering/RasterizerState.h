#pragma once
#include "Engine/Prerequisites.h"

/**
 * @class RasterizerState
 * @brief Administra el estado de rasterización del dispositivo gráfico.
 *
 * Esta clase permite inicializar, actualizar, utilizar y liberar
 * los estados de rasterización mediante Direct3D 11.
 */
class Device;
class DeviceContext;

class
    RasterizerState {
public:

    /**
     * @brief Constructor predeterminado de RasterizerState
	 * y destructor predeterminado de RasterizerState.
     */
    RasterizerState() = default;

    ~RasterizerState() = default;

    /**
     * @brief Inicializa el estado de rasterización.
     * @param device Dispositivo gráfico utilizado para la inicialización
     * @return HRESULT Resultado de la operación de inicialización
     */
    HRESULT
    init(Device device);

    /**
   * @brief Inicializa el estado de rasterización con una configuración específica.
   *
   * @param device Referencia al dispositivo gráfico.
   * @param fill Modo de relleno de los polígonos.
   * @param cull Modo de eliminación de caras.
   * @param frontCCW Indica si las caras frontales utilizan sentido antihorario.
   * @param depthClip Habilita o deshabilita el recorte de profundidad.
   * @return HRESULT Resultado de la operación de inicialización.
   */
    HRESULT
    init(Device& device,
         D3D11_FILL_MODE fill,
         D3D11_CULL_MODE cull,
         bool frontCCW,
         bool depthClip);

    /**
    * @brief Actualiza el estado de rasterización.
    */
    void
    update();


    /**
     * @brief Aplica el estado de rasterización al contexto del dispositivo.
     * @param deviceContext Contexto del dispositivo gráfico donde se aplicará el estado.
     */
    void
    render(DeviceContext& deviceContext);


    void
    destroy();

   /**
   * @brief Obtiene el estado de rasterización actual.
   * @return Puntero a la interfaz ID3D11RasterizerState.
   */
    ID3D11RasterizerState*
    getRasterizerState() const {
    return m_rasterizerState;
    }

private:
    /**
     * @brief Puntero al estado de rasterización de Direct3D 11.
     *
     * Se inicializa como nullptr hasta que se crea el recurso correspondiente.
     */
    ID3D11RasterizerState* m_rasterizerState = nullptr;
};
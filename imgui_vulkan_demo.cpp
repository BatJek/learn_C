#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_vulkan.h>
#include <stdio.h>
#include <stdlib.h>

// Простая программа на Dear ImGui с использованием Vulkan
// Все комментарии на русском языке

// Функция для проверки ошибок Vulkan
#define VK_CHECK_RESULT(f)																				\
{																										\
	VkResult res = (f);																				\
	if (res != VK_SUCCESS)																			\
	{																								\
		fprintf(stderr, "Vulkan error: %d\n", res);													\
		exit(1);																					\
	}																								\
}

// Глобальные переменные для Vulkan
VkInstance          instance;              // Экземпляр Vulkan
VkPhysicalDevice    gpu;                   // Физическое устройство (видеокарта)
VkDevice            device;                // Логическое устройство
VkQueue             queue;                 // Очередь для отправки команд
VkSurfaceKHR        surface;               // Поверхность для отображения
VkSwapchainKHR      swapchain;             // Цепочка переключения
VkRenderPass        renderPass;            // Проход рендеринга
VkPipeline          pipeline;              // Графический конвейер
VkPipelineLayout    pipelineLayout;        // Макет конвейера
VkDescriptorSetLayout descriptorSetLayout; // Макет дескриптора
VkDescriptorPool    descriptorPool;        // Пул дескрипторов
VkDescriptorSet     descriptorSet;         // Набор дескрипторов
VkCommandPool       commandPool;           // Пул команд
VkCommandBuffer     commandBuffer;         // Буфер команд
VkFence             fence;                 // Ограждение для синхронизации
VkSemaphore         imageAvailableSemaphore; // Семафор доступности изображения
VkSemaphore         renderFinishedSemaphore; // Семафор завершения рендеринга
uint32_t            graphicsQueueFamilyIndex; // Индекс семейства очередей графики

// Функция для выбора физического устройства
void pickPhysicalDevice() {
	uint32_t deviceCount = 0;
	vkEnumeratePhysicalDevices(instance, &deviceCount, NULL);
	if (deviceCount == 0) {
		fprintf(stderr, "Не найдено устройств Vulkan\n");
		exit(1);
	}

	VkPhysicalDevice* devices = (VkPhysicalDevice*)malloc(sizeof(VkPhysicalDevice) * deviceCount);
	vkEnumeratePhysicalDevices(instance, &deviceCount, devices);

	// Выбираем первое подходящее устройство
	gpu = devices[0];
	free(devices);
}

// Функция для нахождения семейства очередей графики
uint32_t findQueueFamilyIndex() {
	uint32_t queueFamilyCount = 0;
	vkGetPhysicalDeviceQueueFamilyProperties(gpu, &queueFamilyCount, NULL);
	VkQueueFamilyProperties* queueFamilies = (VkQueueFamilyProperties*)malloc(sizeof(VkQueueFamilyProperties) * queueFamilyCount);
	vkGetPhysicalDeviceQueueFamilyProperties(gpu, &queueFamilyCount, queueFamilies);

	uint32_t index = UINT32_MAX;
	for (uint32_t i = 0; i < queueFamilyCount; i++) {
		VkBool32 presentSupport = false;
		vkGetPhysicalDeviceSurfaceSupportKHR(gpu, i, surface, &presentSupport);

		if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT && presentSupport) {
			index = i;
			break;
		}
	}

	free(queueFamilies);
	return index;
}

// Инициализация Vulkan
void initVulkan(GLFWwindow* window) {
	// Создание экземпляра Vulkan
	VkApplicationInfo appInfo = {};
	appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	appInfo.pApplicationName = "Dear ImGui с Vulkan";
	appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	appInfo.pEngineName = "Без движка";
	appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	appInfo.apiVersion = VK_API_VERSION_1_0;

	uint32_t glfwExtensionCount = 0;
	const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

	VkInstanceCreateInfo createInfo = {};
	createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	createInfo.pApplicationInfo = &appInfo;
	createInfo.enabledExtensionCount = glfwExtensionCount;
	createInfo.ppEnabledExtensionNames = glfwExtensions;

	VK_CHECK_RESULT(vkCreateInstance(&createInfo, NULL, &instance));

	// Создание поверхности для GLFW окна
	glfwCreateWindowSurface(instance, window, NULL, &surface);

	// Выбор физического устройства
	pickPhysicalDevice();

	// Нахождение индекса семейства очередей графики
	graphicsQueueFamilyIndex = findQueueFamilyIndex();

	// Создание логического устройства
	VkDeviceQueueCreateInfo queueCreateInfo = {};
	queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
	queueCreateInfo.queueFamilyIndex = graphicsQueueFamilyIndex;
	queueCreateInfo.queueCount = 1;
	float queuePriority = 1.0f;
	queueCreateInfo.pQueuePriorities = &queuePriority;

	VkPhysicalDeviceFeatures deviceFeatures = {};
	deviceFeatures.samplerAnisotropy = VK_TRUE;

	VkDeviceCreateInfo deviceCreateInfo = {};
	deviceCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
	deviceCreateInfo.queueCreateInfoCount = 1;
	deviceCreateInfo.pQueueCreateInfos = &queueCreateInfo;
	deviceCreateInfo.pEnabledFeatures = &deviceFeatures;
	deviceCreateInfo.enabledExtensionCount = 1;
	const char* deviceExtensions[] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
	deviceCreateInfo.ppEnabledExtensionNames = deviceExtensions;

	VK_CHECK_RESULT(vkCreateDevice(gpu, &deviceCreateInfo, NULL, &device));

	// Получение очереди
	vkGetDeviceQueue(device, graphicsQueueFamilyIndex, 0, &queue);
}

// Очистка Vulkan ресурсов
void cleanupVulkan() {
	vkDestroyDevice(device, NULL);
	vkDestroyInstance(instance, NULL);
}

int main() {
	// Инициализация GLFW
	if (!glfwInit()) {
		fprintf(stderr, "Ошибка инициализации GLFW\n");
		return 1;
	}

	// Установка клиентской библиотеки Vulkan для GLFW
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	GLFWwindow* window = glfwCreateWindow(1280, 720, "Dear ImGui с Vulkan", NULL, NULL);
	if (!window) {
		fprintf(stderr, "Ошибка создания окна GLFW\n");
		glfwTerminate();
		return 1;
	}

	// Инициализация Vulkan
	initVulkan(window);

	// Настройка ImGui
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	ImGui::StyleColorsDark();

	// Настройка ImGui для GLFW
	ImGui_ImplGlfw_InitForVulkan(window, true);

	// Создание пула дескрипторов для ImGui
	VkDescriptorPoolSize pool_sizes[] = 
	{
		{ VK_DESCRIPTOR_TYPE_SAMPLER, 1000 },
		{ VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1000 },
		{ VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1000 },
		{ VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1000 },
		{ VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, 1000 },
		{ VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, 1000 },
		{ VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1000 },
		{ VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1000 },
		{ VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1000 },
		{ VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC, 1000 },
		{ VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, 1000 }
	};
	VkDescriptorPoolCreateInfo pool_info = {};
	pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	pool_info.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
	pool_info.maxSets = 1000;
	pool_info.poolSizeCount = 11;
	pool_info.pPoolSizes = pool_sizes;
	VK_CHECK_RESULT(vkCreateDescriptorPool(device, &pool_info, NULL, &descriptorPool));

	// Настройка ImGui для Vulkan
	ImGui_ImplVulkan_InitInfo init_info = {};
	init_info.Instance = instance;
	init_info.PhysicalDevice = gpu;
	init_info.Device = device;
	init_info.QueueFamily = graphicsQueueFamilyIndex;
	init_info.Queue = queue;
	init_info.PipelineCache = VK_NULL_HANDLE;
	init_info.DescriptorPool = descriptorPool;
	init_info.Allocator = NULL;
	init_info.MinImageCount = 2;
	init_info.ImageCount = 2;
	init_info.CheckVkResultFn = VK_CHECK_RESULT;
	
	// Для простого примера создадим фиктивный renderPass
	VkAttachmentDescription attachment = {};
	attachment.format = VK_FORMAT_B8G8R8A8_UNORM;
	attachment.samples = VK_SAMPLE_COUNT_1_BIT;
	attachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	attachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
	attachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	attachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	attachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

	VkAttachmentReference color_attachment = {};
	color_attachment.attachment = 0;
	color_attachment.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

	VkSubpassDescription subpass = {};
	subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	subpass.colorAttachmentCount = 1;
	subpass.pColorAttachments = &color_attachment;

	VkRenderPassCreateInfo renderPassInfo = {};
	renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
	renderPassInfo.attachmentCount = 1;
	renderPassInfo.pAttachments = &attachment;
	renderPassInfo.subpassCount = 1;
	renderPassInfo.pSubpasses = &subpass;

	VK_CHECK_RESULT(vkCreateRenderPass(device, &renderPassInfo, NULL, &renderPass));

	// Инициализация ImGui с Vulkan
	ImGui_ImplVulkan_Init(&init_info, renderPass);

	// Цикл рендеринга
	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();

		// Начало кадра ImGui
		ImGui_ImplVulkan_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		// Создание окна ImGui с примером содержимого
		ImGui::Begin("Простой пример Dear ImGui с Vulkan");
		ImGui::Text("Привет, мир!");
		ImGui::Text("Это простая программа с Dear ImGui и Vulkan");
		ImGui::Button("Пример кнопки");
		if (ImGui::Button("Нажми меня"))
			ImGui::Text("Кнопка нажата!");
		ImGui::End();

		// Рендеринг ImGui
		ImGui::Render();

		// Выводим ImGui на экран с помощью Vulkan
		// В реальном приложении здесь должен быть полноценный рендеринг с Vulkan
		// Для простоты примера просто обновляем окно
		glfwPollEvents();
		glfwSwapBuffers(window);
	}

	// Очистка ImGui
	ImGui_ImplVulkan_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	// Удаление renderPass
	vkDestroyRenderPass(device, renderPass, NULL);
	
	// Удаление пула дескрипторов
	vkDestroyDescriptorPool(device, descriptorPool, NULL);

	// Очистка Vulkan
	cleanupVulkan();
	glfwDestroyWindow(window);
	glfwTerminate();

	return 0;
}